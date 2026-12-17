#pragma once
// Category IDs from Kerosene's metaped.cpp (see Kerosene-LICENSE.txt).
// Include the additional lower-body layers observed on the wardrobe model.
// No bag, strap, body, hairstyle or makeup entries in the key.
// Gloves are left out too, so a glove change keeps the bag. Up to 1.7 they
// counted. legacyId() is that older key, used once to carry choices over.
struct Outfit {
    uint64_t parts[96]{},legacy[96]{};
    unsigned n=0,ln=0;
    static void insert(uint64_t* a,unsigned& size,uint64_t key) {
        unsigned j=size++;
        while(j && a[j-1]>key) { a[j]=a[j-1]; --j; }
        a[j]=key;
    }
    bool add(unsigned cat,unsigned item) {
        constexpr unsigned clothing[]={
#include "Clothing.inc"
            0x1c7cd7f5,0x0f93a781,0x4e347dc1
        };
        for(unsigned known:clothing) if(known==cat) {
            if(!item || ln>=_countof(legacy)) return false;
            uint64_t key=(uint64_t(cat)<<32)|item;
            insert(legacy,ln,key);
            if(cat!=0xeabe0032 && cat!=0xbf41715d && cat!=0x8947a41c) insert(parts,n,key);
            break;
        }
        return true;
    }
    static uint64_t hash(const uint64_t* a,unsigned size) {
        uint64_t h=14695981039346656037ull;
        for(unsigned i=0;i<size;++i)
            for(int j=0;j<64;j+=8) h=(h^uint8_t(a[i]>>j))*1099511628211ull;
        return size?h:0;
    }
    uint64_t id() const { return hash(parts,n); }
    uint64_t legacyId() const { return hash(legacy,ln); }
};
uint64_t lastLegacy=0,lastRest=0;  // lastRest: the key without any hat, shared by the hat on and off
uint64_t readOutfit(Ped actor) {
    static const bool ok=[] {
        uint64_t s;
        return readGame(0xfe83b0,s) && s==0x3d003e000025c889ull &&
               readGame(0x350170,s) && s==0x7156e820ec834856ull &&
               readGame(0x4b40,s) && s==0x5355575656415741ull &&
               readGame(0x4d9dab0,s) && s==0x2a751049ff018b48ull;
    }();
    if(!ok || !actor.valid()) return 0;
    preview::Guard lock;
    auto a=preview::game<Addr(*)(Ped*)>(0x350170)(&actor);
    unsigned id;
    if(!a || !copy(a+0x9c,id) || !id) return 0;
    Addr m=preview::game<Addr(*)(unsigned)>(0xfe83b0)(id);
    unsigned n;
    if(!m || !copy(m+352,n) || !n || n>512) return 0;
    // Hiding the hat takes its piece out of the list, but it is still part of the outfit: keep counting it
    // while nothing else about the clothes changed. One entry per ped body.
    static struct { unsigned id,cat,item; uint64_t rest; } hats[4];
    Outfit result,rest;
    unsigned hat=0,hatCat=0;
    for(unsigned j=0;j<n;++j) {
        Addr block=value<Addr>(m+360+(j/3)*8);
        Addr item=block?value<Addr>(block+(j%3)*40):0;
        unsigned fields[2];
        if(!item || !copy(item+80,fields) || !result.add(fields[1],fields[0])) return 0;
        if(fields[1]==0x9925c067 || fields[1]==0xb8f8d0ae) { hat=fields[0]; hatCat=fields[1]; } else rest.add(fields[1],fields[0]);
    }
    auto* mem=&hats[0];
    for(auto& h:hats) { if(h.id==id) { mem=&h; break; } if(!h.id && mem->id) mem=&h; }
    if(mem->id!=id) { mem->id=id; mem->item=0; }
    if(hat) { mem->cat=hatCat; mem->item=hat; mem->rest=rest.id(); }
    else if(mem->item && mem->rest==rest.id()) { if(!result.add(mem->cat,mem->item)) return 0; }
    else mem->item=0;
    lastLegacy=result.legacyId();
    lastRest=rest.id();
    return result.id();
}
int readChoice(const Character& c,uint64_t id) {
    wchar_t key[48];
    swprintf(key,48,L"%ls_%016llX",c.key,(unsigned long long)id);
    const int v=int(GetPrivateProfileIntW(L"Outfits",key,-1,settingsPath));
    return v>=0 && v<count?v:-1;
}
bool writeChoice(const Character& c,uint64_t id,int style) {
    wchar_t key[48],v[8];
    swprintf(key,48,L"%ls_%016llX",c.key,(unsigned long long)id);
    swprintf(v,8,L"%d",style);
    return WritePrivateProfileStringW(L"Outfits",key,v,settingsPath)!=FALSE;
}
void bindOutfit(Character& c,uint64_t id) {
    if(c.outfit==id) return;
    int before=c.style();
    c.outfit=id;
    c.overrideStyle=-1;
    if(id && settingsPath[0]) {
        // A choice under the current key always wins, including a saved 0.
        int v=readChoice(c,id);
        if(v<0 && lastLegacy && lastLegacy!=id) {
            v=readChoice(c,lastLegacy);
            if(v>0 && writeChoice(c,id,v)) logLine("Stash Bag: carried an older saved choice over to this outfit");
        }
        if(v<0 && lastRest && lastRest!=id) v=readChoice(c,lastRest);  // a hat on or off is the same outfit
        if(v>0) c.overrideStyle=v;
    }
    if(before!=c.style()) c.refresh();
}
void saveOutfit(Character& c,int style) {
    if(!c.outfit) {
        showNotification("Stash Bag: outfit unavailable. No change saved.");
        return;
    }
    if(!writeChoice(c,c.outfit,style)) {
        showNotification("Stash Bag: could not save outfit style.");
        return;
    }
    if(lastRest && lastRest!=c.outfit) writeChoice(c,lastRest,style);
    c.overrideStyle=style?style:-1;
    c.refresh();
}
void trackOutfit(Character& c,Ped actor,bool force) {
    static ULONGLONG next=0;
    if(!force && GetTickCount64()<next) return;
    next=GetTickCount64()+500;
    bindOutfit(c,readOutfit(actor));
}
