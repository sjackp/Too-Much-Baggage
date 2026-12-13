#pragma once
// Each catalog appearance's 0xd0f4280f attribute is an item in
// MetaPed category 0x36f78b53 (bagstraps). Index order matches appearances.
constexpr Hash straps[]={
    0,0xd6b3ed6f,0xeb811709,0x0a025e07,0x7fc0bfba,0x9000e03a,
    0xa2bb857f,0xb432a86d,0x38c6b1c7,0xcbeb61da,0x7788b94a,
    0xc0214a46,0x6f0a2815,0x61b38d68,0xe6ce97a0,0x1718f834
};
static_assert(_countof(straps)==count);
constexpr uint64_t wear=0x33E80177B03DA5B6ull, takeOff=0xD91AA37E72B91618ull;

// See the build 1.0.2.1 single-piece loader in Kerosene/src/metaped.cpp.
// Read back the worn category before adding or removing any preview piece.
struct Fitting {
    Hash item=0;
    unsigned gender=0;
    Addr ped=0;
};
bool inspectStrap(Ped player,Fitting& result) {
    Guard lock;
    Addr ped=game<Addr(*)(Ped*)>(0x526e340)(&player);
    if(!ped) return false;
    Addr model=value<Addr>(ped+0x20);
    unsigned gender,ecs,n;
    if(!model || !copy(model+0x264,gender) || !copy(ped+0x9c,ecs)) return false;
    Addr meta=game<Addr(*)(unsigned)>(0xfe83b0)(ecs);
    if(!meta || !copy(meta+0x160,n) || !n || n>512) return false;
    result={0, unsigned(gender!=0 && gender!=0xf6a70676),ped};
    for(unsigned i=0;i<n;i++) {
        Addr block=value<Addr>(meta+0x168+8*(i/3));
        Addr def=block?value<Addr>(block+0x28*(i%3)):0;
        unsigned cat;
        if(!def || !copy(def+0x54,cat)) return false;
        if(cat==0x36f78b53 || cat==0x198c9a6e || cat==0xbb96160d) {
            if(result.item || !copy(def+0x50,result.item) || !result.item) return false;
        }
    }
    return true;
}
struct Strap {
    struct alignas(16) Key { Hash item,pack,flags,pad; } key{};
    Addr body=0;
    bool added=false, stopped=false;
    ULONGLONG first=0,next=0;
    void stop(const char* reason) { stopped=true; logLine(reason); }
    void update(Ped owner,int index,ULONGLONG now) {
        if(stopped || added || now<next) return;
        next=now+100;
        if(!first) first=now;
        if(now-first>3000) { stop("Stash Bag: strap load timeout"); return; }
        if(!key.item) {
            Fitting f{};
            if(!inspectStrap(owner,f)) return;
            if(f.item) { stop("Stash Bag: keeping existing strap"); return; }
            body=f.ped;
            Guard lock;
            game<Key*(*)(Key*,Hash,unsigned,Hash)>(0x1a67930)(&key,straps[index],f.gender,0);
            if(key.item!=straps[index]) { stop("Stash Bag: no matching strap key"); return; }
            key.flags=(key.flags&0xff00ffffu)|0xf0000u;
        }
        {
            Guard lock;
            if(!game<bool(*)(const Key*)>(0x19e4dd0)(&key)) {
                Key out{};
                alignas(16) float pos[4]{};
                alignas(16) uint64_t callbacks[8]{};
                game<void*(*)(Key*,const Key*,unsigned,const float*,void*,void*)>(0x7a0e80)(
                    &out,&key,0,pos,callbacks,callbacks+4);
                if(std::memcmp(&out,&key,12)) stop("Stash Bag: strap request rejected");
                return;
            }
        }
        Fitting f{};
        if(!inspectStrap(owner,f) || f.ped!=body || f.item) return;
        uint64_t lo=uint64_t(key.pack)<<32 | key.item;
        added=vh::invoke<BOOL>(wear,owner,lo,key.flags,TRUE)!=FALSE;
        if(!added) { stop("Stash Bag: strap wear failed"); return; }
        logLine("Stash Bag: preview strap applied");
    }
    void clear(Ped owner) {
        Fitting f{};
        if(added && exists(owner) && inspectStrap(owner,f) && f.ped==body && f.item==key.item &&
           !exists(PED::_GET_FIRST_ENTITY_PED_IS_CARRYING(owner)))
            vh::invoke<void>(takeOff,owner,key.item);
        *this={};
    }
};

