#pragma once
// Build 1794606036. Read the live shop focus path and row labels. No UI
// objects are retained across frames without rechecking their identity.
#define ROW_SLOT 1
#define ROW_LOG "Stash Bag"
namespace wardrobe {
#include "WardrobeMenu.h"
bool visible=false;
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
    View v{};
    if (!(pad::start() && who>=0 && locate(v))) {
        if(visible) logLine("Stash Bag: left Accessories");
        if((pad::state.load()>>8)==ROW_SLOT) pad::set(pad::Off);
        shared().alive[ROW_SLOT].store(0);
        preview::sample.update(preview::runtime,player,0,GetTickCount64());
        visible=false; selector={}; return false;
    }
    if(!visible) {
        char msg[96];
        std::snprintf(msg,sizeof(msg),"Stash Bag: matched wardrobe Accessories, %d stock rows",v.watchIndex+1);
        logLine(msg);
    }
    visible=true;
    bool mine=false;
    Key button=enter(v,mine);
    static const bool canPreview=preview::supported();
    Ped model{};
    const char* lookup="wardrobe preview unavailable";
    if(canPreview) {
        model=preview::wardrobeActor(player,lookup,mine && selector.mode==Selector::Mode::Focus && button==Key::Select);
        // Learn the outfit as soon as it is shown, before any glove change.
        if(model.valid() && selector.mode!=Selector::Mode::List) trackOutfit(characters[who],model,false);
    }
    if(!mine) selector={};
    else {
        const auto before=selector.mode;
        if(before==Selector::Mode::Stock) {
            // This row was just highlighted, from Watches or a neighbour.
            button=Key::None;
            if(canPreview) trackOutfit(characters[who],model,true);
            selector.step(4,who,Key::None);
            selector.step(4,who,Key::Down);
        } else {
            if(before==Selector::Mode::List && button==Key::Select && settingsPath[0] && canPreview) {
                auto& ch=characters[who];
                auto current=readOutfit(model);
                if(current!=ch.outfit || !current) {
                    bindOutfit(ch,current);
                    selector.draft=ch.style();
                    showNotification("Stash Bag: outfit changed or unavailable. Try again.");
                    button=Key::None;
                }
            }
            selector.step(4,who,button);
        }
        leave(selector.mode==Selector::Mode::Stock,selector.mode==Selector::Mode::List,button);
        if(before!=selector.mode) {
            char msg[96];
            std::snprintf(msg,sizeof(msg),"Stash Bag: wardrobe mode=%d action=%d",int(selector.mode),int(button));
            logLine(msg);
        }
        if(button==Key::Select && !model.valid()) logLine(lookup);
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
    }
    return true;
}
}
