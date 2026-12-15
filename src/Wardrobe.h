#pragma once
// Build 1794606036. Read the live shop focus path and row labels. No UI
// objects are retained across frames without rechecking their identity.
namespace wardrobe {
using Addr = uintptr_t;
enum class Key { None, Up, Down, Left, Right, Select, Back };
#include "WardrobePad.h"
bool visible=false;
template<class T> bool copy(Addr address, T& result) {
    SIZE_T n = 0;
    return address >= 0x10000 && ReadProcessMemory(GetCurrentProcess(),
        reinterpret_cast<const void*>(address), &result, sizeof(result), &n) && n == sizeof(result);
}
template<class T> T value(Addr address) {
    T result{};
    return copy(address, result) ? result : T{};
}
Addr child(Addr parent, unsigned index) {
    if (!parent || index >= value<unsigned>(parent + 0x16c)) return 0;
    const Addr list = value<Addr>(parent + 0x170);
    return list ? value<Addr>(list + index * 8) : 0;
}
struct Box { float width, height, left, top; };
struct View { Box rows[6]; int cursor, watchIndex, jewelryIndex; float width, height; Addr watches,jewelry; };
constexpr unsigned path[] = {0x4ce02008,0xd32fea40,0x879feda4,0x8a596bb3,
    0x1468e4ae,0x6f7ec94b,0x5d891b62,0x3f15ae6d,0x9c5c7f1f,0x80d03186,0xe61816ca};
constexpr unsigned labels[] = {0x8d10f235,0x50f178c2,0xa43a55a5,0xd3aad586,0xdbe270f9};
constexpr Addr controllerVT = 0x61b9f10;
bool inspect(Addr base, Addr c, View& v) {
    unsigned focus[12]{};
    if (!c || value<Addr>(c) != base + controllerVT || value<unsigned>(c+0x80)!=12 ||
        !copy(c+0x88,focus) || std::memcmp(focus,path,sizeof(path)) ||
        (value<unsigned>(c+0x1a8)!=5 && value<unsigned>(c+0x1a8)!=6)) return false;
    v.cursor = value<int>(c+0x1a0);
    const unsigned total=value<unsigned>(c+0x1a8);
    if (v.cursor<0 || unsigned(v.cursor)>=total) return false;
    const Addr context = value<Addr>(c+0x48);
    Addr node = value<Addr>(context+0x10);
    if (!node || value<unsigned>(node+0x134)!=path[2]) return false;
    v.width = value<float>(node+0x118);
    v.height = value<float>(node+0x11c);
    if (!(v.width>=640 && v.width<=16384 && v.height>=360 && v.height<=8640)) return false;
    constexpr unsigned branches[] = {3,0,0,1,0,0,0,0};
    for (unsigned i=0;i<_countof(branches);++i) {
        node=child(node,branches[i]);
        if (!node || value<unsigned>(node+0x134)!=path[i+3]) return false;
    }
    if (value<Addr>(node)!=base+0x631b060 || value<unsigned>(node+0x16c)!=total) return false;
    unsigned expected=0, optional=0;
    for (unsigned i=0;i<total;++i) {
        Addr r=child(node,i), t=child(r,3);
        if (!r || !t || value<Addr>(r+0x70)!=node || value<Addr>(t)!=base+0x61a2c90 ||
            (int(i)==v.cursor && value<unsigned>(r+0x134)!=focus[11])) return false;
        const unsigned label=value<unsigned>(t+0x198);
        // F147DC34 is a legitimate stock category on some saves.
        // Preserve it and match the remaining labels in their original order.
        if(label==0xf147dc34 && i>0 && expected<4 && !optional) {
            ++optional;
        } else {
            if(expected>=5 || (label!=labels[expected] &&
                !(expected==4 && (label==0x7e91cb52 || label==0xd5605a54 || label==0x6df31cf2)))) return false;
            if(expected==3) { v.jewelry=r; v.jewelryIndex=int(i); }
            if(expected==4) { v.watches=r; v.watchIndex=int(i); }
            ++expected;
        }
        Box& b=v.rows[i];
        if (!copy(r+0x118,b) || !(b.width>0 && b.height>0 && b.left>=0 && b.top>=0 &&
            b.left+b.width<=v.width && b.top+b.height*2<v.height &&
            (!i || b.top>v.rows[i-1].top))) return false;
    }
    return expected==5 && optional==total-5 && v.watchIndex==int(total)-1;
}

// The runner allocates the shop controllers in the game's primary heap.
// Locate aligned vtables incrementally. Cache the controller while the menu
// is open, including visits to sibling tabs.
bool locate(View& v) {
    const Addr base = reinterpret_cast<Addr>(getGameBase());
    static Addr active=0, scan=0x130000000ull;
    static ULONGLONG next=0;
    static std::array<Addr,32768> block;
    if (!base) return false;
    if(active && inspect(base,active,v)) return true;
    active=0;
    unsigned end=pad::serial.load();
    for(unsigned i=0;i<128 && i<end;++i) {
        Addr c=pad::recent[(end-1-i)%128].load();
        if(c && inspect(base,c,v)) { active=c; return true; }
    }
    // Include controllers built before the plugin was registered.
    static bool scanned=false;
    if(pad::factory && scanned) return false;
    if (GetTickCount64()<next) return false;
    for (int n=0;n<48;++n) {
        const Addr start=scan;
        scan+=sizeof(block);
        if (scan>=0x149400000ull) {scan=0x130000000ull; scanned=true; next=GetTickCount64()+500;}
        if (!copy(start,block)) continue;
        for (size_t i=0;i<block.size();i+=2) {
            if (block[i]!=base+controllerVT) continue;
            const Addr candidate=start+i*8;
            pad::recent[pad::serial.fetch_add(1)%128].store(candidate);
            if (inspect(base,candidate,v)) {
                active=candidate;
                return true;
            }
        }
    }
    return false;
}

#include "Preview.h"
#include "Outfit.h"
struct Selector {
    enum class Mode { Stock, Focus, List };
    Mode mode=Mode::Stock;
    int previous=-1, draft=0, owner=-1;
    void step(int row,int who,Key input) {
        if (owner!=who) { *this={}; owner=who; }
        if (row!=4) mode=Mode::Stock;
        if (mode==Mode::Stock) {
            if (row==4 && previous==4 && input==Key::Down) {
                mode=Mode::Focus;
                draft=characters[who].style();
            }
        } else if (mode==Mode::Focus) {
            if (input==Key::Select) mode=Mode::List;
            if (input==Key::Back || input==Key::Up || input==Key::Down) mode=Mode::Stock;
        } else if (input==Key::Back) {
            draft=characters[who].style();
            mode=Mode::Focus;
        } else if (input==Key::Select) {
            saveOutfit(characters[who],draft);
            draft=characters[who].style();
            mode=Mode::Focus;
        } else if (input==Key::Up || input==Key::Left) draft=(draft+count-1)%count;
        else if (input==Key::Down || input==Key::Right) draft=(draft+1)%count;
        previous=row;
    }
} selector;

#include "Row.h"
bool tick(int who,Ped player) {
    Key button=pad::event.exchange(Key::None);
    View v{};
    const bool found=pad::target && who>=0 && locate(v);
    if (!found) {
        if(visible) logLine("Stash Bag: left Accessories");
        pad::set(pad::Off);
        preview::sample.update(preview::runtime,player,0,GetTickCount64());
        visible=false; selector={}; return false;
    }
    if(!visible) logLine("Stash Bag: matched wardrobe Accessories and Watches");

    visible=true;
    const auto before=selector.mode;
    if (button!=Key::None) {
        char msg[96];
        std::snprintf(msg,sizeof(msg),"Stash Bag: GameInput action=%d native row=%d",int(button),v.cursor);
        logLine(msg);
    }
    static const bool canPreview=preview::supported();
    Ped model{};
    if(v.cursor==v.watchIndex && canPreview) {
        model=preview::wardrobeActor(player);
        if(before==Selector::Mode::Stock && button==Key::Down)
            trackOutfit(characters[who],model,true);
        if(before==Selector::Mode::List && button==Key::Select && settingsPath[0]) {
            auto& ch=characters[who];
            auto current=readOutfit(model);
            if(current!=ch.outfit || !current) {
                bindOutfit(ch,current);
                selector.draft=ch.style();
                showNotification("Stash Bag: outfit changed or unavailable. Try again.");
                button=Key::None;
            }
        }
    }
    selector.step(v.cursor==v.watchIndex?4:-1,who,button);
    if(button!=Key::None || pad::event.load()==Key::None)
        pad::set(selector.mode==Selector::Mode::List ? pad::List :
             selector.mode==Selector::Mode::Focus ? pad::Focus :
             v.cursor==v.watchIndex ? pad::Last : pad::Off);
    if (before!=selector.mode) {
        char msg[96];
        std::snprintf(msg,sizeof(msg),"Stash Bag: wardrobe mode=%d native row=%d",int(selector.mode),v.cursor);
        logLine(msg);
    }
    paint(v);
    if(canPreview) {
        const int style=selector.mode==Selector::Mode::Stock?0:selector.draft;
        Ped actor=style ? model : Ped{};
        if(actor!=player && style && !preview::runtime.free(player)) actor={};
        if(style && actor!=preview::sample.owner)
            logLine(!actor.valid()?"Stash Bag: no available wardrobe actor":
                    actor==player?"Stash Bag: visible player":"Stash Bag: visible wardrobe copy");
        preview::sample.update(preview::runtime,actor,actor.valid()?style:0,GetTickCount64());
    } else if(before!=selector.mode) logLine("Stash Bag: preview build checks failed");
    return true;
}
}
