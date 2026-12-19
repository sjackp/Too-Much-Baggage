#include <windows.h>
#include <intrin.h>
#include <array>
#include <atomic>
#include <initializer_list>
#ifdef STASHBAG_TRACE_OUTFIT
#include <map>
#include <string>
#endif
#include "MinHook.h"
#include <cstdio>
#include "main.h"
#include "natives.h"

namespace {
constexpr uint32_t kBuild = 1794606036;
constexpr uint64_t kGetModel = 0x6DEF2C9A2589560Cull;
// MurmurHash3_x64_128 low halves of the two player duffel model names.
constexpr uint64_t kDuffleA = 0xCC8B2EC5037E818Dull;
constexpr uint64_t kDuffleB = 0x419A2B6C5F4CEA18ull;
constexpr uintptr_t kMissionFlagRva = 0x98F84A8;
// Story script 08d17348 maps these appearance hashes to 15 catalog items
// at 0xe4554. Numbers 01 to 15 follow that script's order. 16 to 19 are finished
// duffels from the clothing tables that the script does not list. Append only:
// saved choices are these numbers.
constexpr Hash appearances[] = {
    0, 0x8BCE06CA, 0x8946555A, 0xF8B73437, 0xDDDB48F9, 0x8C3D09AD,
    0x5817D454, 0xF5E3E4FC, 0x49817119, 0x294AE535, 0x5F219A86,
    0x294BA8A9, 0xA491D273, 0x254666F5, 0xFAA79A62, 0x650002FE,
    0xE53DDF16, 0x647726A8, 0x91B8F5D0, 0x8B03C78E,
};
constexpr int count = _countof(appearances);
// Two of them are registered under a different ID than their clothing item.
// The game's scripts use the registered one. Keep the item ID as a second try.
constexpr struct { int style; Hash item; } itemIds[] = {{17, 0x4EC99ED3}, {18, 0x16C71334}};
bool useItemId[count]{};
Hash itemId(int style) {
    for (const auto& entry : itemIds) if (entry.style == style) return entry.item;
    return 0;
}
Hash styleHash(int style) { return useItemId[style] ? itemId(style) : appearances[style]; }
bool isStyle(Hash hash, int style) { return hash && (hash == appearances[style] || hash == itemId(style)); }
constexpr int kDefault = 0;
constexpr uint64_t getAppearance = 0x24F3F576C9731D15ull;

// Story script 91b50d5d uses this with a ped and style 01. On this build
// it validates the hash and sets the ped component field at +0x314.
// The resolver at 0x2FACFAF consults it for the 0x88632B9E placeholder.
constexpr uint64_t setPedStyle = 0x047A20AA90AD25A6ull;

struct Character {
    Hash hash;
    const char* name;
    const wchar_t* key;
    int choice = kDefault;
    int applied = -1;
    Ped owner{};
    bool rejected = false;
    bool resetPending = false;
    ULONGLONG retryAt = 0;
    int lastBag = -2;
    uint64_t outfit=0;
    int overrideStyle=-1;
    uint64_t commitRest=0;  // confirmed in the wardrobe, not yet seen on the player
    int commitStyle=0;
    ULONGLONG commitUntil=0;
    int style() const { return overrideStyle<0?choice:overrideStyle; }
    void refresh() {
        resetPending=style()==0 && applied>0;
        retryAt=0;
        rejected=false;
    }
};

std::array<Character, 2> characters{{
    {0x072B3FF4, "Jason", L"Jason"},
    {0xD058819F, "Lucia", L"Lucia"},
}};

wchar_t settingsPath[MAX_PATH]{};
HMODULE moduleHandle;
bool menuOpen = false;
bool keyboardRegistered = false;
size_t selected = 0;
enum class Input { None, Toggle, Row, Previous, Next, Reset };
Input pendingInput = Input::None;

bool exists(Entity entity) {
    return entity.valid() && ENTITY::DOES_ENTITY_EXIST(entity);
}

bool isDuffle(Entity entity) {
    if (!exists(entity) || !ENTITY::IS_ENTITY_AN_OBJECT(entity)) return false;
    const uint64_t model = vh::invoke<uint64_t>(kGetModel, entity);
    return model == kDuffleA || model == kDuffleB;
}

template <typename T>
bool readGame(uintptr_t rva, T& out) {
    const auto base = reinterpret_cast<uintptr_t>(getGameBase());
    SIZE_T bytes = 0;
    return base && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(base + rva),
                                     &out, sizeof(out), &bytes) && bytes == sizeof(out);
}

bool gameplayVisible() {
    return !STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS() &&
           CAM::IS_SCREEN_FADED_IN() && CAM::IS_GAMEPLAY_CAM_RENDERING();
}

bool freeRoam() {
    uint8_t mission = 0;
    return readGame(kMissionFlagRva, mission) && mission == 0 && gameplayVisible();
}

void loadSettings() {
    const DWORD length = GetModuleFileNameW(moduleHandle, settingsPath, MAX_PATH);
    if (!length || length >= MAX_PATH) {
        settingsPath[0] = L'\0';
        return;
    }
    wchar_t* slash = wcsrchr(settingsPath, L'\\');
    constexpr wchar_t filename[] = L"StashBag.ini";
    if (!slash || slash - settingsPath + 1 + _countof(filename) > MAX_PATH) {
        settingsPath[0] = L'\0';
        return;
    }
    wcscpy(slash + 1, filename);
    for (auto& character : characters) {
        const UINT value = GetPrivateProfileIntW(L"NewBags", character.key, -1, settingsPath);
        if (value < count) character.choice = static_cast<int>(value);
    }
}

void saveChoice(const Character& character) {
    const int choice = character.choice;
    wchar_t value[8];
    swprintf(value, _countof(value), L"%d", choice);
    if (!settingsPath[0] ||
        !WritePrivateProfileStringW(L"NewBags", character.key, value, settingsPath)) {
        showNotification("Stash Bag: choice applies for this session. Could not save StashBag.ini.");
    }
}

int playerCharacter(Ped player) {
    for (size_t index = 0; index < characters.size(); ++index) {
        const Entity record = PERSCHAR::VI_GET_PERSISTENT_CHARACTER(characters[index].hash);
        if (record.valid() && PERSCHAR::_GET_PERSCHAR_PED_INDEX(record) == player) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

void setChoice(Character& character, int choice) {
    if (choice == character.choice) return;
    character.choice = choice;
    character.refresh();
    saveChoice(character);
}

void syncStyle(Character& character, Ped player, ULONGLONG now) {
    if (character.style() == kDefault && !character.resetPending) return;
    const bool changed = !(character.owner == player) || character.applied != character.style();
    if (character.owner == player && now < character.retryAt) return;
    const Hash style = styleHash(character.style());
    const bool ok = vh::invoke<BOOL>(setPedStyle, player, style) != FALSE;
    if ((changed && !character.rejected) || character.rejected == ok) {
        char line[160];
        std::snprintf(line, sizeof(line), "Stash Bag 1.9.6: %s ped style %02d (%08X) %s",
                      character.name, character.style(), unsigned(style), ok ? "accepted" : "rejected");
        logLine(line);
    }
    character.owner = player;
    character.rejected = !ok;
    character.retryAt = now + (ok ? 500 : 1500);
    if (ok) {
        character.applied = character.style();
        character.resetPending = false;
    }
}

int carriedStyle(Ped player) {
    Entity bag = PED::_GET_FIRST_ENTITY_PED_IS_CARRYING(player);
    if (!isDuffle(bag)) return -1;
    const Hash hash = vh::invoke<Hash>(getAppearance, reinterpret_cast<Any>(&bag));
    for (int i = 1; i < count; ++i) {
        if (isStyle(hash, i)) return i;
    }
    return 0;
}

void observeBag(Character& character, Ped player) {
    const int style = carriedStyle(player);
    if (style == character.lastBag) return;
    character.lastBag = style;
    char line[128];
    std::snprintf(line, sizeof(line), "Stash Bag 1.9.6: %s requested=%02d carried=%d",
                  character.name, character.style(), style);
    logLine(line);
}

#include "Wardrobe.h"

void keyboard(DWORD key, WORD, BYTE, BOOL, BOOL alt, BOOL held, BOOL released) {
    if (alt || held || released) return;
    if (wardrobe::visible) return;
    if (key == 'G' && (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
        (GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
        pendingInput = Input::Toggle;
    } else if (menuOpen) {
        switch (key) {
        case VK_ESCAPE: pendingInput = Input::Toggle; break;
        case VK_UP:
        case VK_DOWN: pendingInput = Input::Row; break;
        case VK_LEFT: pendingInput = Input::Previous; break;
        case VK_RIGHT: pendingInput = Input::Next; break;
        case VK_BACK: pendingInput = Input::Reset; break;
        }
    }
}

void drawMenu(int active) {
    drawRect(0.035f, 0.24f, 0.34f, 0.23f, 0x131822F0);
    drawText("Character defaults", 0.052f, 0.254f, 0.029f, 0xFFFFFFFF, 0);
    for (size_t index = 0; index < characters.size(); ++index) {
        const auto& character = characters[index];
        const float y = 0.293f + 0.042f * static_cast<float>(index);
        char choice[40] = "Game default";
        if (character.choice) std::snprintf(choice, sizeof(choice), "Style %02d", character.choice);
        if (index == selected) drawRect(0.044f, y, 0.322f, 0.037f, 0x334A66FF);
        drawText(character.name, 0.052f, y + 0.004f, 0.024f, 0xFFFFFFFF, 0);
        drawText(choice, 0.355f, y + 0.004f, 0.024f, 0xFFFFFFFF, 2);
    }
    char status[80] = "Waiting for Jason or Lucia";
    if (characters[selected].rejected) {
        std::snprintf(status, sizeof(status), "Game rejected this style. Retrying.");
    } else if (active >= 0 && selected != static_cast<size_t>(active)) {
        std::snprintf(status, sizeof(status), "Saved for when you play as %s", characters[selected].name);
    } else if (active >= 0) {
        const int style = characters[active].lastBag;
        if (style > 0) std::snprintf(status, sizeof(status), "Carrying   %s   /   Style %02d",
                                     characters[active].name, style);
        else std::snprintf(status, sizeof(status), "%s", style == 0 ?
                           "Carrying a bag with an unknown style" : "No stash bag detected");
    }
    drawText(status, 0.052f, 0.386f, 0.019f, 0xE1EAF8FF, 0);
    drawText("Arrows  Select style     Backspace  Reset     Esc  Close",
             0.052f, 0.426f, 0.018f, 0xBDC9D9FF, 0);
}

void run() {
    constexpr uint64_t natives[] = {
        setPedStyle, getAppearance, kGetModel, 0xD1F0E9882BD42914ull, 0x5C8A0210F5D85AB9ull,
        0xCFF4391AEED220A9ull, 0x9351E011CE38F58Eull,
        0xB0D3D66927F932D5ull, 0x6471F11FF69D8A77ull, 0xB7CB1BED799F158Eull,
        0x0430B50DC8065BD9ull, 0xAD6886E212DF34E0ull,
    };
    if (getGameVersion() != kBuild) {
        logLine("Stash Bag: unsupported game build.");
        return;
    }
    for (uint64_t native : natives) {
        if (!nativeExists(native)) {
            logLine("Stash Bag: a required native is unavailable.");
            return;
        }
    }
    loadSettings();
    wardrobe::pad::start();
    keyboardHandlerRegister(keyboard);
    keyboardRegistered = true;
    logLine("Stash Bag 1.9.6: character styles. Ctrl+Shift+G opens the menu.");
    int previous = -1;
    while (true) {
        const Input input = pendingInput;
        pendingInput = Input::None;
        if (input == Input::Toggle) menuOpen = !menuOpen;
        const Ped player = PLAYER::PLAYER_PED_ID();
        const int active = exists(player) ? playerCharacter(player) : -1;
        if (wardrobe::tick(active,player)) {
            menuOpen = false;
            previous = -1;
            WAIT(0);
            continue;
        }
        // Also in a mission: the Chapter 3 safehouse wardrobe is one.
        bool settling = false;
        if (active >= 0 && characters[active].commitRest && gameplayVisible()) {
            auto& character = characters[active];
            const ULONGLONG now = GetTickCount64();
            settling = wardrobe::settle(character, wardrobe::readOutfit(player), now);
            if (!settling) syncStyle(character, player, now);
        }
#ifdef STASHBAG_TRACE_OUTFIT
        if (exists(player) && gameplayVisible()) wardrobe::readOutfit(player);
#endif
        if (!freeRoam()) {
            menuOpen = false;
            previous = -1;
            WAIT(40);
            continue;
        }
        if (menuOpen) {
            if (input == Input::Toggle && active >= 0) selected = static_cast<size_t>(active);
            if (input == Input::Row) selected = 1 - selected;
            auto& character = characters[selected];
            if (input == Input::Reset) setChoice(character, kDefault);
            if (input == Input::Previous) setChoice(character, (character.choice + count - 1) % count);
            if (input == Input::Next) setChoice(character, (character.choice + 1) % count);
        }
        if (active >= 0) {
            auto& character = characters[active];
            if (previous != active) {
                character.retryAt = 0;
                character.lastBag = -2;
            }
            if (!settling) {
                wardrobe::trackOutfit(character,player,previous!=active);
                syncStyle(character, player, GetTickCount64());
            }
            observeBag(character, player);
        }
        previous = active;
        if (menuOpen) {
            blockGameInput(VH_BLOCK_KEYBOARD);
            drawMenu(active);
        }
        WAIT(menuOpen ? 0 : 100);
    }
}
}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        moduleHandle = module;
        DisableThreadLibraryCalls(module);
        scriptRegister(module, run);
    } else if (reason == DLL_PROCESS_DETACH) {
        if (!reserved) wardrobe::pad::stop();
        if (keyboardRegistered) keyboardHandlerUnregister(keyboard);
        scriptUnregister(module);
    }
    return TRUE;
}
