#pragma once
// Category IDs from Kerosene's metaped.cpp (see Kerosene-LICENSE.txt).
// Include the additional lower-body layers observed on the wardrobe model.
// No bag, strap, body, hairstyle or makeup entries in the key.
struct Outfit {
    uint64_t parts[96]{};
    unsigned n=0;
    bool add(unsigned cat,unsigned item) {
        constexpr unsigned clothing[]={
#include "Clothing.inc"
            0x1c7cd7f5,0x0f93a781,0x4e347dc1
        };
        for(unsigned known:clothing) if(known==cat) {
            if(!item || n>=_countof(parts)) return false;
            uint64_t key=(uint64_t(cat)<<32)|item;
            unsigned j=n++;
            while(j && parts[j-1]>key) { parts[j]=parts[j-1]; --j; }
            parts[j]=key;
            break;
        }
        return true;
    }
    uint64_t id() const {
        uint64_t hash=14695981039346656037ull;
        for(unsigned i=0;i<n;++i)
            for(int j=0;j<64;j+=8) hash=(hash^uint8_t(parts[i]>>j))*1099511628211ull;
        return n?hash:0;
    }
};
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
    Outfit result;
    for(unsigned j=0;j<n;++j) {
        Addr block=value<Addr>(m+360+(j/3)*8);
        Addr item=block?value<Addr>(block+(j%3)*40):0;
        unsigned fields[2];
        if(!item || !copy(item+80,fields) || !result.add(fields[1],fields[0])) return 0;
    }
    return result.id();
}
void outfitKey(const Character& c,wchar_t (&key)[48]) {
    swprintf(key,48,L"%ls_%016llX",c.key,(unsigned long long)c.outfit);
}
void bindOutfit(Character& c,uint64_t id) {
    if(c.outfit==id) return;
    int before=c.style();
    c.outfit=id;
    c.overrideStyle=-1;
    if(id && settingsPath[0]) {
        wchar_t key[48]; outfitKey(c,key);
        UINT v=GetPrivateProfileIntW(L"Outfits",key,-1,settingsPath);
        if(v>0 && v<count) c.overrideStyle=int(v);
    }
    if(before!=c.style()) c.refresh();
}
void saveOutfit(Character& c,int style) {
    if(!c.outfit) {
        showNotification("Stash Bag: outfit unavailable. No change saved.");
        return;
    }
    wchar_t key[48],v[8];
    outfitKey(c,key);
    swprintf(v,8,L"%d",style);
    if(!WritePrivateProfileStringW(L"Outfits",key,style?v:nullptr,settingsPath)) {
        showNotification("Stash Bag: could not save outfit style.");
        return;
    }
    c.overrideStyle=style?style:-1;
    c.refresh();
}
void trackOutfit(Character& c,Ped actor,bool force) {
    static ULONGLONG next=0;
    if(!force && GetTickCount64()<next) return;
    next=GetTickCount64()+500;
    bindOutfit(c,readOutfit(actor));
}
