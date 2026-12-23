# Too Much Baggage guide

[Back to the README](README.md)

## Tested setups

You need GTA VI Xbox 1.0.2.1 (build `1794606036`). On any other game build the mod turns itself off.

| Runner | Status | Last checked |
|---|---|---|
| Vodka 0.8.1 (`6B261629`), both wardrobe mods, no other loader | Tested by author | 2026-12-22 |
| Vodka 0.8.1 (`6B261629`), both wardrobe mods, with ViceHook 0.28.1, VISE 0.9.5 and TrueKeys 0.6.2 together | Tested by author | 2026-12-22 |
| Vodka 0.9.0, 2.0.3 with Glove Compartment 2.0.3, Leonida Outfitters 2.1.0 (Wardrobe Studio version) and ViceHook 0.29.2 | Tested by author | 2026-12-23 |
| larp-more-better 0.8.1, 2.0.3 with Glove Compartment 2.0.3, Leonida Outfitters 2.1.0 (Immersive version), ViceHook 0.31.0 and VISE 0.9.8 | Tested by author | 2026-12-24 |
| Vodka 0.9.0, 2.0.2 with Glove Compartment, Marina, ViceHook 0.31.0 and VISE 0.9.8 | Tested by author | 2026-12-23 |
| larp-more-better 0.8.1, 2.0.2 with Glove Compartment, Marina, ViceHook 0.31.0 and VISE 0.9.8 | Tested by author | 2026-12-23 |
| LarpCity v1.4-rc.2, 2.0.2 with Glove Compartment, Marina, ViceHook 0.31.0 and VISE 0.9.8 | Tested by author | 2026-12-23 |
| Vodka 0.9.0, 2.0.1 with my other mods | Tested by author | 2026-12-22 |
| larp-more-better 0.8.1, 2.0.1 with my other mods | Tested by author | 2026-12-22 |
| LarpCity v1.4-rc.2, 2.0.1 with my other mods | Tested by author | 2026-12-22 |
| Other Vodka builds, other LARP versions, VIctory | Untested | – |

2.0 doesn’t read your controller or keyboard and doesn’t use any runner code, so it depends on much less than older versions did. If you use a runner that isn’t tested, please tell us how it goes.

## Install

1. Close the game.
2. If you have an older version, delete `StashBag.asi` and the `StashBagUI` folder. Two versions at once will clash.
3. Copy `StashBag.dll` into the runner’s native mods folder and start the game.

Keep `StashBag.ini` in the same folder to keep your choices. You can remove ViceHook if none of your other mods need it.

## How to use it

Open **Accessories** at a wardrobe and choose **Stash Bags**. Move across the tiles to see each bag on your character, then press **Wear** to keep one.

A check marks the bag you saved for this outfit. To go back to the character’s usual bag, highlight that tile and press **Remove**.

There are 19 bags for each character. Highlighting a tile only previews it. Nothing is saved until you press Wear.

### How choices are matched

The mod saves a separate choice for each recognized combination of clothing and accessories. Identical combinations share a choice, even when saved as different outfits. Changing a recognized item can select a different choice.

Bag pieces and gloves are left out of matching, so changing gloves doesn’t change the bag an outfit remembers. Putting on or taking off a hat, shades, mask, headgear, body armor or jacket keeps the bag too, unless that exact combination has its own saved choice.

The chosen appearance is passed to the game as the character’s default for newly created bags. The mod reads bags you already carry and doesn’t replace them. The game handles the bag, its contents and animations.

## Known issues

| Symptom | What to do |
|---|---|
| The tile colors don’t match the bags | Known. The colors are placeholders for now. Go by the preview on your character |
| The first bag doesn’t show when the tiles first open | Known. Move to another tile and back |
| No preview | Something carried can block the temporary bag. Put carried items away |
| A bag you already carry didn’t change | Only newly created bags use your choice |
| A different choice appears after changing clothes | Choices belong to an outfit, so changing clothes can bring up a different saved choice |

Text is in English only.

## Compatibility with other mods

- **Glove Compartment 2.0.2 or newer and Brian’s Boatworks & Marina 1.2.4:** work together. Update all of them. With older versions, one of the mods can fail to start.
- **ViceHook, VISE and TrueKeys:** not needed. 2.0.2 works with ViceHook 0.31.0 and VISE 0.9.8 installed. TrueKeys 0.6.2 was last tested with 2.0.
- **Home Sweet Home 0.4.1, Leonida Motels and Checking Out:** 2.0.2 works alongside all three.
- **Leonida Outfitters 2.1.0 (formerly Wardrobe Studio):** works with 2.0.3. With older versions, **Stash Bags** is missing from the wardrobe. The Wardrobe Studio and Immersive versions are tested, Immersive + Pause Menu isn’t.
- **Homestead, ExtendedShops:** not tested. Another mod that changes the wardrobe menu may conflict.

## Saves and uninstalling

- Choices are stored in `StashBag.ini` beside the DLL. `[NewBags]` holds each character’s fallback bag, if you set one in an older version. The other entries hold your choice per outfit.
- Your choices are not written into your game save.
- To uninstall, close the game and remove `StashBag.dll`. Delete `StashBag.ini` and `StashBag.log` too if you want to remove your choices.

## Getting help

See [Report a problem](README.md#report-a-problem) for community links and what to include.

## Credits

Includes adapted [ViceHook](https://github.com/0x000NULL/vicehook) code by Ethan Aldrich, [MinHook](https://github.com/TsudaKageyu/minhook) by Tsuda Kageyu, and native declarations based on the GTA VI NativeDB. Clothing category information is based on Kerosene. Their license texts are included. See [LICENSE](LICENSE) and [ViceHook-NOTICE.md](ViceHook-NOTICE.md).
