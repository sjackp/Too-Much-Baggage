#pragma once
// 48391b87:0x450f and 0x1be51 both return task type 0x5a3. The
// first creates a catalog item, the second creates a bare model.
// Strong-handle layout from ViceHook src/spawn.cpp (see ViceHook-LICENSE).
struct BagTask {
    static constexpr uint64_t create=0x38DF8677F06E106Cull;
    alignas(16) uint64_t holder[4]{};
    unsigned slot=0;
    bool running() const { return unsigned(holder[0])!=0; }
    unsigned token() {
        Addr tls=__readgsqword(0x58);
        const Addr base=Addr(getGameBase());
        for(unsigned i=0;i<128;++i) {
            Addr block=value<Addr>(tls+i*8);
            if(!block) continue;
            Addr ctx=value<Addr>(block+0x1478);
            if(!ctx || value<Addr>(value<Addr>(ctx)+32)!=base+0x3dd2e0) continue;
            Addr prog=game<Addr(*)(Addr)>(0x3dd2e0)(ctx);
            unsigned count=value<unsigned>(prog+0x144);
            Addr ranges=value<Addr>(prog+0x148);
            if(!ranges || count>128) continue;
            // The token is program-local. Other programs can import this
            // task at a different index, so resolve by the type record hash.
            static Addr cachedProgram=0;
            static unsigned cachedToken=0;
            if(prog && prog==cachedProgram && cachedToken) {slot=i;return cachedToken;}
            static std::array<unsigned char,136*512> records;
            for(unsigned j=0;j<count;++j) {
                struct Range { Addr module,unused; unsigned first,end; } r{};
                if(!copy(ranges+24*j,r) || r.end<=r.first || r.end-r.first>1000000) continue;
                Addr types=value<Addr>(r.module+48);
                if(!types) continue;
                for(unsigned first=0;first<r.end-r.first;first+=512) {
                    unsigned n=r.end-r.first-first;
                    if(n>512) n=512;
                    SIZE_T len=0;
                    if(!ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(types+first*136ull),
                       records.data(),n*136,&len) || len!=n*136) break;
                    for(unsigned k=0;k<n;k++) {
                        Addr hash;
                        std::memcpy(&hash,records.data()+136*k+16,8);
                        if(hash!=0x5a67ca801eb43ec7ull) continue;
                        slot=i; cachedProgram=prog; cachedToken=r.first+first+k;
                        return cachedToken;
                    }
                }
            }
        }
        return 0;
    }
    bool begin(Hash appearance,Vector3 pos) {
        if(running()) return false;
        unsigned type=token();
        if(!type) { logLine("Stash Bag: object task type unavailable"); return false; }
        Addr task=vh::invoke<Addr>(create,appearance,pos,Vector3{},TRUE,uint64_t(0),type);
        if(!task || !value<Addr>(task)) return false;
        game<void(*)(void*,Addr)>(0x381a110)(holder,task);
        return running();
    }
    // Never unpin an unfinished task, even when the wardrobe closes.
    bool poll(Object& result) {
        Addr block=value<Addr>(__readgsqword(0x58)+slot*8);
        Addr ctx=value<Addr>(block+0x1470);
        Addr slots=value<Addr>(ctx+0x1610);
        unsigned stride=value<unsigned>(ctx+0x161c);
        if(!slots || !stride || !running()) return false;
        Addr at=value<Addr>(slots+((holder[0]>>4)&0xffffff)*stride)&0x00ffffffffffffffull;
        uint64_t cells[8]{};
        if(!copy(at,cells) || ((cells[2]>>16)&255)!=5) return false;
        result=cells[4]?Object{}:Object{cells[5],cells[6]};
        game<void(*)(void*,Addr)>(0x205d410)(holder,0);
        std::memset(holder,0,sizeof(holder));
        return true;
    }
};
