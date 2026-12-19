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
// lastRest: the key without extras, so putting one on or off keeps the outfit.
// lastHatless: the key without the hat only, the fallback 1.9.5 and earlier saved.
uint64_t lastLegacy=0,lastRest=0,lastHatless=0;
bool isHat(unsigned cat) { return cat==0x9925c067u || cat==0xb8f8d0aeu; }
// Extras go on and off outside the outfit: the wardrobe copy can wear shades the player does not, and armor or
// a mask comes on in play. Seen live: hats, shades, a mask and body armor, headgear. Same list as Glove Compartment.
bool isExtra(unsigned cat) {
    for(unsigned c:{0x9925c067u,0x1d79b81cu,0xf9c3eb12u,0xb8f8d0aeu,  // hats
                    0xd49a5421u,0xbe054c73u,0x1c1dd8ceu,              // shades
                    0x7505ef42u,0xad29236eu,0xd06bd5b2u,              // masks
                    0xf8bb65beu,                                      // body armor
                    0xbcc9a791u,                                      // headgear
                    0xb82d0dbau})  // jacket: armor takes Lucia's off and leaves it off
        if(cat==c) return true;
    return false;
}
#ifdef STASHBAG_TRACE_OUTFIT
// Diagnostic only: the clothing pieces behind each key, once per ped body and change.
void traceOutfit(unsigned body,uint64_t fp,uint64_t rest,const std::string& pieces) {
    static std::map<unsigned,uint64_t> seen;
    if(seen[body]==fp) return;
    seen[body]=fp;
    char head[160];
    std::snprintf(head,sizeof(head),"Stash Bag TRACE body %08X: key %016llX rest %016llX",body,(unsigned long long)fp,(unsigned long long)rest);
    logLine(head);
    for(size_t at=0;at<pieces.size();at+=180) logLine(("Stash Bag TRACE  "+pieces.substr(at,180)).c_str());
}
#endif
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
    Outfit result,hatless,bare;
#ifdef STASHBAG_TRACE_OUTFIT
    std::string pieces;
#endif
    unsigned hat=0,hatCat=0;
    for(unsigned j=0;j<n;++j) {
        Addr block=value<Addr>(m+360+(j/3)*8);
        Addr item=block?value<Addr>(block+(j%3)*40):0;
        unsigned fields[2];
        if(!item || !copy(item+80,fields) || !result.add(fields[1],fields[0])) return 0;
        if(isHat(fields[1])) { hat=fields[0]; hatCat=fields[1]; }
        else { hatless.add(fields[1],fields[0]); if(!isExtra(fields[1])) bare.add(fields[1],fields[0]); }
#ifdef STASHBAG_TRACE_OUTFIT
        char pair[24];
        std::snprintf(pair,sizeof(pair)," %08X:%08X",fields[1],fields[0]);
        pieces+=pair;
#endif
    }
    auto* mem=&hats[0];
    for(auto& h:hats) { if(h.id==id) { mem=&h; break; } if(!h.id && mem->id) mem=&h; }
    if(mem->id!=id) { mem->id=id; mem->item=0; }
    if(hat) { mem->cat=hatCat; mem->item=hat; mem->rest=hatless.id(); }
    else if(mem->item && mem->rest==hatless.id()) { if(!result.add(mem->cat,mem->item)) return 0; }
    else mem->item=0;
    lastLegacy=result.legacyId();
    lastRest=bare.id();
    lastHatless=hatless.id();
#ifdef STASHBAG_TRACE_OUTFIT
    traceOutfit(id,result.id(),lastRest,pieces);
#endif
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
        if(v<0 && lastHatless && lastHatless!=id) v=readChoice(c,lastHatless);
        if(v<0 && lastRest && lastRest!=id) v=readChoice(c,lastRest);  // an extra on or off is the same outfit
        // A choice saved before an item counted as an extra: keep it for when the extra comes off.
        if(v>=0 && lastRest && lastRest!=id && readChoice(c,lastRest)<0) writeChoice(c,lastRest,v);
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
    if(lastHatless && lastHatless!=c.outfit) writeChoice(c,lastHatless,style);
    if(lastRest && lastRest!=c.outfit) writeChoice(c,lastRest,style);
    c.commitRest=lastRest; c.commitStyle=style; c.commitUntil=0;
    c.overrideStyle=style?style:-1;
    c.refresh();
}
// After the wardrobe closes the player may wear other extras than the preview, with an older
// choice of their own: the confirmed one goes there too. True while still waiting.
bool settle(Character& c,uint64_t id,ULONGLONG now) {
    if(!c.commitRest) return false;
    if(!c.commitUntil) c.commitUntil=now+6000;
    if(now>=c.commitUntil) {
        logLine("Stash Bag: wardrobe exit outfit did not match the confirmed one");
        c.commitRest=0;
        return false;
    }
    if(!id || lastRest!=c.commitRest || now<c.commitUntil-5750) return true;
    writeChoice(c,id,c.commitStyle);
    if(lastHatless && lastHatless!=id) writeChoice(c,lastHatless,c.commitStyle);
    c.outfit=0;
    bindOutfit(c,id);
    c.commitRest=0;
    logLine("Stash Bag: wardrobe exit choice applied on player");
    return false;
}
void trackOutfit(Character& c,Ped actor,bool force) {
    static ULONGLONG next=0;
    if(!force && GetTickCount64()<next) return;
    next=GetTickCount64()+500;
    bindOutfit(c,readOutfit(actor));
}
