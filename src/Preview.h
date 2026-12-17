#pragma once
namespace preview {
template<class F> F game(Addr rva) { return reinterpret_cast<F>(Addr(getGameBase())+rva); }
#include "BagTask.h"
#include "WardrobeActor.h"

bool supported() {
    uint64_t sig=0;
    if(!readGame(0x350170,sig) || sig!=0x7156e820ec834856ull ||
       !readGame(0x2a6520,sig) || sig!=0xec83485357565641ull ||
       !readGame(0x4b40,sig) || sig!=0x5355575656415741ull ||
       !readGame(0x4d9dab0,sig) || sig!=0x2a751049ff018b48ull) return false;
    if(!readGame(0x381a110,sig) || sig!=0x5756544156415741ull ||
       !readGame(0x205d410,sig) || sig!=0x5756544156415741ull ||
       !readGame(0x3dd2e0,sig) || sig!=0x38c0834848418b48ull) return false;
    for(uint64_t id:std::array<uint64_t,9>{BagTask::create,0x6C660BB25792A0F9ull,
        0xF6BAC47309907DF6ull,0x7E308D8712FF28D0ull,0x42E65B68B32C7387ull,
        0x0CA3380A0F4B08A6ull,0xB91E61D3008BA4FCull,0x7B5833A6470AD5C0ull,
        0x37B27ED0E86B4B03ull})
        if(!nativeExists(id)) return false;
    return true;
}

struct Game {
    // Story 08d17348:12676e..1267c8 uses this pair for human_duffle_back.
    // The carry task belongs to the item and targets the visible wardrobe actor.
    static constexpr Hash config=0xf381087c, slot=0x831e3be5;
    BagTask task;
    bool begin(Ped owner,Hash appearance) {
        return task.begin(appearance,ENTITY::GET_ENTITY_COORDS(owner,TRUE));
    }
    bool poll(Object& result) { return task.poll(result); }
    bool matches(Object bag,int style) {
        return isDuffle(bag) && isStyle(vh::invoke<Hash>(getAppearance,reinterpret_cast<Any>(&bag)),style);
    }
    bool free(Ped player) { return !exists(PED::_GET_FIRST_ENTITY_PED_IS_CARRYING(player)); }
    bool carried(Ped player,Object bag) { return PED::_GET_FIRST_ENTITY_PED_IS_CARRYING(player)==bag; }
    void discard(Object bag,bool issued) {
        if(!exists(bag)) return;
        if(issued) PED::DETACH_CARRIABLE_ENTITY(bag,FALSE,FALSE);
        if(exists(bag)) ENTITY::DELETE_ENTITY(reinterpret_cast<Any>(&bag));
    }
    void prepare(Object bag) {
        ENTITY::SET_ENTITY_VISIBLE(bag,FALSE);
        ENTITY::SET_ENTITY_COLLISION(bag,FALSE,FALSE,FALSE);
        TASK::_REQUEST_CARRIABLE_CONFIG(config,bag);
    }
    bool ready(Object bag) { return TASK::_HAS_REQUESTED_CARRIABLE_CONFIG_LOADED(config,bag); }
    void carry(Object bag,Ped owner) {
        TASK::TASK_CARRIABLE(bag,config,owner,slot,0);
    }
    void reveal(Object bag) { ENTITY::SET_ENTITY_VISIBLE(bag,TRUE); }
} runtime;

// One pending creation at a time. A cancelled asynchronous result must be
// collected and deleted even if the wardrobe or character has changed.
struct Sample {
    enum Phase { Idle, Delay, Creating, Loading, Binding, Worn, Failed };
    Phase phase=Idle;
    Ped owner{};
    Object bag{};
    int index=0;
    ULONGLONG since=0;
    bool cancelled=false;
    bool secondTry(ULONGLONG now) {
        if(!itemId(index) || useItemId[index]) return false;
        useItemId[index]=true;
        since=now;
        logLine("Stash Bag: trying this style's clothing item ID");
        return true;
    }
    template<class Engine> void update(Engine& e,Ped player,int style,ULONGLONG now) {
        bool changed=style!=index || owner!=player;
        if(phase==Creating) {
            cancelled|=changed;
            if(!e.poll(bag)) {
                if(!cancelled && now-since>10000) {
                    logLine("Stash Bag: slow catalog task, awaiting cleanup");
                    cancelled=true;
                }
                return;
            }
            if(cancelled) {
                if(bag.valid()) e.discard(bag,false);
                *this={}; return;
            }
            if(!bag.valid() || !e.matches(bag,index) || !e.free(owner)) {
                if(bag.valid()) e.discard(bag,false);
                bag={}; phase=secondTry(now)?Delay:Failed;
                logLine("Stash Bag: preview creation failed, appearance mismatch or occupied"); return;
            }
            e.prepare(bag);
            since=now; phase=Loading;
            logLine("Stash Bag: catalog appearance verified, requesting carry config");
            return;
        }
        if(changed) {
            if(bag.valid()) e.discard(bag,phase==Binding || phase==Worn);
            *this={};
            if(!style) return;
            index=style;owner=player;since=now;phase=Delay;
        }
        if(phase==Idle || phase==Failed) return;
        if(phase==Delay) {
            if(now-since<160 || !e.free(owner)) return;
            since=now;
            phase=e.begin(owner,styleHash(index))?Creating:secondTry(now)?Delay:Failed;
            logLine(phase==Creating?"Stash Bag: creating temporary catalog bag":"Stash Bag: catalog request failed");
            return;
        }
        if(phase==Loading) {
            if(!e.free(owner) || now-since>4000) {
                e.discard(bag,false); bag={}; phase=Failed;
                logLine("Stash Bag: carry config timeout or occupied"); return;
            }
            if(!e.ready(bag)) return;
            if(!e.matches(bag,index)) {
                e.discard(bag,false); bag={}; phase=Failed;
                logLine("Stash Bag: preview lost its catalog identity"); return;
            }
            e.carry(bag,owner); phase=Binding; since=now;
            return;
        }
        if(e.carried(owner,bag)) {
            if(phase==Binding) {
                e.reveal(bag); phase=Worn;
                char msg[96];
                std::snprintf(msg,sizeof(msg),"Stash Bag: game reports carrying preview %02d (%08X)",index,unsigned(styleHash(index)));
                logLine(msg);
            }
        } else if(phase==Worn || now-since>2000 || !e.free(owner)) {
            e.discard(bag,true); bag={}; phase=Failed;
            logLine("Stash Bag: carry not accepted or lost, preview removed");
        }
    }
} sample;
}
