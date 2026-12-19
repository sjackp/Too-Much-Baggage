#include "../src/StashBag.cpp"
#include <cassert>

namespace {
int calls; bool reject; uint32_t received; uint64_t nativeId;
uint64_t args[16],result[2];
size_t argc;
void* imageBase;
}
bool carrying=true, attached=false, shown=false;
int opacity=0;
unsigned deleted=0;
BOOL spawnObject(uint64_t model, Vector3, Object* object) {
    assert(model==kDuffleA);
    *object={3,42}; return TRUE;
}
void nativeInit(uint64_t id){nativeId=id; argc=0;}
void nativePush64(uint64_t v){args[argc++]=v;}
uint64_t* nativeCall(){
    result[0]=result[1]=0;
    switch(nativeId){
    case 0xD1F0E9882BD42914ull: result[0]=1;break;
    case 0x5C8A0210F5D85AB9ull:
    case 0x0430B50DC8065BD9ull:
    case 0xB7CB1BED799F158Eull: result[0]=1;break;
    case 0x6471F11FF69D8A77ull: result[0]=1;break;
    case 0xB0D3D66927F932D5ull: result[0]=carrying?2:0;break;
    case 0x6C660BB25792A0F9ull:
    case 0x4F1ED7B7E7660CD7ull: break;
    case 0x805BFB3500369134ull: result[0]=shown;break;
    case 0x272487E09EC3EA2Aull: result[0]=shown;break;
    case 0xB050D415E44AFE9Dull: result[0]=opacity;break;
    case 0x37B27ED0E86B4B03ull: assert(args[0]==3);shown=args[2];break;
    case 0xE2618458F20896D4ull: assert(args[0]==3);opacity=int(args[2]);break;
    case 0xF6BAC47309907DF6ull: assert(args[0]==3);break;
    case 0x54F86920946442C7ull: assert(args[0]==3 && args[2]==1); attached=true;break;
    case 0x6B68FAC1EAB5C3ADull: result[0]=attached;break;
    case 0x42E65B68B32C7387ull: assert(reinterpret_cast<Object*>(args[0])->a==3); ++deleted; attached=false;break;
    case kGetModel: result[0]=kDuffleA;break;

    case 0x0CA3380A0F4B08A6ull:
        assert(argc==7 && args[0]==3 && args[1]==42 && args[2]==0xf381087c);
        assert(args[3]==1 && args[4]==42 && args[5]==0x831e3be5 && args[6]==0);
        break;
    case setPedStyle:
        assert(argc==3 && args[0]==1 && args[1]==42);
        ++calls;
        received=uint32_t(args[2]);
        result[0]=!reject;
        break;
    case getAppearance:
        assert(argc==1 && reinterpret_cast<Entity*>(args[0])->a==2);
        result[0]=appearances[4];break;
    default:assert(false);
    }
    return result;
}
BOOL nativeExists(uint64_t) { return TRUE; }
void scriptRegister(HMODULE, void (*)()) {}
void scriptUnregister(HMODULE) {}
void scriptWait(DWORD) {}
void keyboardHandlerRegister(KeyboardHandler) {}
void keyboardHandlerUnregister(KeyboardHandler) {}
void blockGameInput(uint32_t) {}
void logLine(const char*) {}
void showNotification(const char*) {}
int createTexture(const char*) {return 1;}
void drawImage(int,float,float,float,float,float) {}
void drawRect(float, float, float, float, uint32_t) {}
void drawText(const char*, float, float, float, uint32_t, int) {}
uint32_t getGameVersion() { return kBuild; }
void* getGameBase() { return imageBase; }




// A small UI tree with the same offsets as the observed game build.
struct Node {
    unsigned char data[512]{};
    uintptr_t links[6]{};
    uintptr_t address() { return reinterpret_cast<uintptr_t>(data); }
    template<class T> void put(unsigned offset,T v) {
        assert(offset + sizeof(v) <= sizeof(data));
        std::memcpy(data+offset,&v,sizeof(v));
    }
    void link(unsigned i,Node& node) {
        links[i]=node.address();
        put(0x170,reinterpret_cast<uintptr_t>(links));
        put(0x16c,i+1);
    }
};
void checkView() {
    using namespace wardrobe;
    Node c,context,nodes[11],rows[6],titles[6];
    constexpr uintptr_t base=0x140000000ull;
    c.put(0,base+controllerVT);
    c.put(0x48,context.address());
    context.put(0x10,nodes[2].address());
    c.put(0x80,12);
    c.put(0x1a8,5);
    c.put(0x1a0,4);
    c.put(0x88+44,0xa92bb1b5u);
    for(unsigned i=0;i<11;++i){
        c.put(0x88+4*i,path[i]);
        nodes[i].put(0x134,path[i]);
    }
    nodes[2].put(0x118,3840.f);
    nodes[2].put(0x11c,2160.f);
    unsigned branches[]={3,0,0,1,0,0,0,0};
    for(int i=0;i<8;++i)nodes[i+2].link(branches[i],nodes[i+3]);
    nodes[10].put(0,base+0x631b060);
    for(int i=0;i<5;++i){
        nodes[10].link(i,rows[i]);
        rows[i].put(0x70,nodes[10].address());
        rows[i].put(0x118,Box{976.f,128.f,64.f,314.75f+i*125.f});
        rows[i].link(3,titles[i]);
        titles[i].put(0,base+0x61a2c90);
        titles[i].put(0x198,labels[i]);
    }
    rows[4].put(0x134,0xa92bb1b5u);
    View v{};
    assert(inspect(base,c.address(),v) && v.cursor==4);
    titles[4].put(0x198,123u);
    titles[2].put(0x198,124u);
    assert(!inspect(base,c.address(),v));
    titles[4].put(0x198,labels[4]);
    titles[2].put(0x198,labels[2]);
    nodes[10].put(0x16c,4);
    assert(!inspect(base,c.address(),v));
    nodes[10].put(0x16c,5);
    // A save with the extra stock category must preserve all rows.
    c.put(0x1a8,6u);
    c.put(0x1a0,5);
    c.put(0x88+44,0x12345678u);
    unsigned shifted[]={labels[0],0xf147dc34u,labels[1],labels[2],labels[3],labels[4]};
    for(unsigned i=0;i<6;i++) {
        nodes[10].link(i,rows[i]);
        rows[i].put(0x70,nodes[10].address());
        rows[i].put(0x118,Box{976.f,128.f,64.f,314.75f+i*125.f});
        rows[i].link(3,titles[i]);
        titles[i].put(0,base+0x61a2c90);
        titles[i].put(0x198,shifted[i]);
    }
    rows[5].put(0x134,0x12345678u);
    assert(inspect(base,c.address(),v) && v.watchIndex==5 && v.jewelryIndex==4 && v.cursor==5);
    // Unknown stock categories are accepted anywhere, also after Watches.
    titles[1].put(0x198,123u);
    assert(inspect(base,c.address(),v));
    for(unsigned i=0;i<6;i++) titles[i].put(0x198,i<5?labels[i]:456u);
    assert(inspect(base,c.address(),v) && v.watchIndex==5 && v.lastLabel==456u);
    for(unsigned i=0;i<6;i++) titles[i].put(0x198,700u+i);
    assert(!inspect(base,c.address(),v));
    c.put(0x48,uintptr_t(0));
    assert(!inspect(base,c.address(),v));
    puts("PASS: live layout fixture, mismatched rows, stale context");
}
void checkPad() {
    using namespace wardrobe;
    pad::Filter filter;
    pad::Reading p{};
    auto press=[&](unsigned b){ ++p.sequence; return filter.apply(p,b); };
    assert(press(4)==4);
    pad::set(pad::Last);
    // No plugin row on screen: the game keeps its own button.
    assert(press(0)==0 && press(128)==128 && press(0)==0);
    shared().alive[1].store(GetTickCount64());
    assert(press(128)==0 && pad::state.load()==(pad::Focus|1<<8));
    assert(pad::event.exchange(Key::None)==Key::Down);
    assert(filter.apply(p,128)==0 && press(128)==0);
    assert(press(4)==0 && pad::event.exchange(Key::None)==Key::Select);
    pad::set(pad::List);
    assert(press(4)==0 && pad::event.load()==Key::None);
    assert(press(8|16)==16 && pad::event.exchange(Key::None)==Key::Back);
    pad::set(pad::Off);
    assert(press(8)==0 && press(0)==0 && press(8)==8);
    puts("PASS: GameInput filtering, hold, replay, Cross and Circle");
}
void checkPreview(){
    using namespace wardrobe::preview;
    struct Fake {
        Hash hash=0; int removed=0, detached=0;
        bool busy=false, complete=false, bound=false, requested=false, visible=false, wrong=false;
        bool begin(Ped p,Hash h){ assert(p.a==1 && !hash);hash=h;return true;}
        bool poll(Object& o){if(!complete)return false;o={3,42};return true;}
        bool matches(Object o,int i){return o.a==3 && isStyle(hash,i) && !wrong;}
        bool free(Ped){return !busy && !bound;}
        bool carried(Ped p,Object b){return p.a==1 && b.a==3 && bound;}
        void discard(Object o,bool issued){
            assert(o.a==3 && hash); ++removed; if(issued) ++detached;
            hash=0; requested=visible=bound=false;
        }
        void prepare(Object o){assert(o.a==3);}
        bool ready(Object){return true;}
        void carry(Object o,Ped p){assert(!busy && o.a==3 && p.a==1);requested=true;}
        void reveal(Object){assert(bound);visible=true;}
    } e;
    Game{}.carry({3,42},{1,42});
    Sample p;
    ULONGLONG t=0;
    auto step=[&](int i){p.update(e,{1,42},i,t+=200);};
    e.busy=true;step(1);step(1);assert(!e.hash);
    e.busy=false;step(1);step(0);
    assert(p.cancelled && !e.removed);
    e.complete=true;step(0);assert(e.removed==1 && !e.detached);
    for(int i=1;i<count;++i){
        step(i);step(i);step(i);step(i);
        assert(e.hash==appearances[i] && e.requested && !e.visible);
        e.bound=true;step(i);assert(e.visible && p.phase==Sample::Worn);
    }
    step(0);assert(e.detached==count-1 && !e.hash);
    e.wrong=true;step(1);step(1);step(1);
    assert(!e.hash && p.phase==Sample::Failed && !e.requested);
    e.wrong=false;step(2);step(2);step(2);step(2);t+=2100;step(2);
    assert(!e.hash && p.phase==Sample::Failed && e.detached==count);
    t+=200; step(0);
    // A renamed bag gets one more attempt with its clothing item ID.
    e.wrong=true; step(17); step(17); assert(e.hash==0x647726A8);
    step(17); assert(!e.hash && p.phase==Sample::Delay);
    e.wrong=false; step(17); step(17); assert(p.phase!=Sample::Failed && styleHash(17)==0x4EC99ED3);
    useItemId[17]=false;
    puts("PASS: carry acknowledgement, all variants, mismatched appearance, occupied player, cancellation and timeout");
}
// Map the runner as data only. Rebase the reader slot as Windows would.
void checkRunner(const char* file) {
    auto handle=CreateFileA(file,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    assert(handle!=INVALID_HANDLE_VALUE);
    auto mapping=CreateFileMappingA(handle,nullptr,PAGE_READONLY|SEC_IMAGE_NO_EXECUTE,0,0,nullptr);
    assert(mapping);
    auto data=static_cast<unsigned char*>(MapViewOfFile(mapping,FILE_MAP_READ,0,0,0));
    assert(data);
    auto nt=reinterpret_cast<IMAGE_NT_HEADERS*>(data+reinterpret_cast<IMAGE_DOS_HEADER*>(data)->e_lfanew);
    auto copy=static_cast<unsigned char*>(VirtualAlloc(nullptr,nt->OptionalHeader.SizeOfImage,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    assert(copy);
    std::memcpy(copy,data,nt->OptionalHeader.SizeOfHeaders);
    unsigned slot=0;
    switch(nt->FileHeader.TimeDateStamp) {
    case 0x6b1b6aac: slot=0xf5d4e0; break;
    case 0x6b1d04ed: slot=0xf2e570; break;
    case 0x6b1dabc2: slot=0xf97cd0; break;
    default: assert(false && "Unknown Vodka build"); return;
    }
    auto offset=*reinterpret_cast<uintptr_t*>(data+slot)-nt->OptionalHeader.ImageBase;
    assert(offset+37<nt->OptionalHeader.SizeOfImage);
    std::memcpy(copy+offset,data+offset,37);
    *reinterpret_cast<uintptr_t*>(copy+slot)=uintptr_t(copy+offset);
    assert(wardrobe::pad::gamepadReader(uintptr_t(copy))==copy+offset);
    *reinterpret_cast<uintptr_t*>(copy+slot)=0;
    assert(!wardrobe::pad::gamepadReader(uintptr_t(copy)));
    *reinterpret_cast<uintptr_t*>(copy+slot)=uintptr_t(copy+offset);
    copy[offset+32]^=1;
    assert(!wardrobe::pad::gamepadReader(uintptr_t(copy)));
    VirtualFree(copy,0,MEM_RELEASE);
    UnmapViewOfFile(data);CloseHandle(mapping);CloseHandle(handle);
    puts("PASS: installed runner and altered reader rejection");
}
void checkStyle() {
    using namespace wardrobe;
    Node n;
    constexpr unsigned normal=0xd8b16220,selected=0x4f96f920;
    n.put(0x12c,selected);
    n.put(0x88,uintptr_t(7));
    WatchStyle s{n.address(),selected,normal,11};
    auto refresh=[](Addr addr,bool) {
        auto key=value<unsigned>(addr+0x12c);
        *reinterpret_cast<Addr*>(addr+0x88)=key==0xd8b16220?11:7;
    };
    assert(s.apply(true,refresh) && value<Addr>(n.address()+0x88)==11);
    assert(value<unsigned>(n.address()+0x12c)==selected);
    assert(s.apply(true,refresh) && s.apply(false,refresh));
    assert(value<Addr>(n.address()+0x88)==7);
    n.put(0x12c,123u);
    assert(!s.apply(true,refresh) && value<unsigned>(n.address()+0x12c)==123);
    puts("PASS: native style request, key restoration, re-entry, stale key refusal");
}
void checkOutfits() {
    using namespace wardrobe;
    Outfit a,b;
    assert(!a.id());
    a.add(0x70d4be6a,11); a.add(0xd7c6badd,12);
    b.add(0xd7c6badd,12); b.add(0x70d4be6a,11);
    b.add(0x36f78b53,0xb432a86d);
    assert(a.id() && a.id()==b.id());
    b.add(0x9925c067,33);
    assert(a.id()!=b.id());
    wchar_t dir[MAX_PATH]{};
    assert(GetTempPathW(MAX_PATH,dir));
    assert(GetTempFileNameW(dir,L"sbo",0,settingsPath));
    Character c=characters[1],other=characters[0];
    c.choice=2;
    bindOutfit(c,a.id());
    assert(c.style()==2);
    saveOutfit(c,7);
    assert(c.style()==7 && c.choice==2);
    bindOutfit(other,a.id());
    assert(other.style()==0);
    bindOutfit(c,b.id());
    assert(c.style()==2);
    saveOutfit(c,5);
    bindOutfit(c,a.id());
    assert(c.style()==7);
    saveOutfit(c,0);
    assert(c.style()==2);
    bindOutfit(c,b.id());
    assert(c.style()==5);
    c.applied=5;
    c.choice=0;
    bindOutfit(c,a.id());
    assert(c.style()==0 && c.resetPending);
    assert(DeleteFileW(settingsPath));
    settingsPath[0]=0;
    puts("PASS: separate outfit styles, character fallback, strap exclusion, reset and persistence");
}
void checkExtras() {
    using namespace wardrobe;
    assert(isExtra(0xd49a5421) && isExtra(0xf8bb65be) && isExtra(0xb82d0dba) && isExtra(0xbcc9a791) && !isExtra(0x70d4be6a) && !isExtra(0x485ee834));
    wchar_t dir[MAX_PATH]{};
    assert(GetTempPathW(MAX_PATH,dir) && GetTempFileNameW(dir,L"sbx",0,settingsPath));
    lastLegacy=0;
    auto see=[](Character& c,uint64_t id,uint64_t hatless,uint64_t rest) {
        c.outfit=0; c.overrideStyle=-1; lastHatless=hatless; lastRest=rest; bindOutfit(c,id); return c.style(); };
    Character c=characters[1]; c.choice=2;
    // Saved by 1.9.5 while wearing a jacket: armor then takes the jacket off.
    assert(writeChoice(c,100,7) && see(c,100,100,50)==7 && readChoice(c,50)==7);
    assert(see(c,101,101,50)==7);
    // The preview wears shades, the player does not and has an older choice.
    assert(writeChoice(c,200,3));
    see(c,201,201,200); saveOutfit(c,9);
    lastHatless=202; lastRest=60;
    assert(settle(c,202,1000) && settle(c,202,2000));   // other clothes
    lastHatless=lastRest=200;
    assert(!settle(c,200,2100) && c.style()==9 && readChoice(c,200)==9 && !c.commitRest);
    see(c,201,201,200); saveOutfit(c,0);
    assert(settle(c,200,10000));                        // too early
    assert(!settle(c,200,10300) && c.style()==2);       // Default included
    saveOutfit(c,4);
    assert(settle(c,0,20000) && !settle(c,0,26000) && !c.commitRest);
    assert(DeleteFileW(settingsPath)); settingsPath[0]=0;
    lastRest=lastHatless=0;
    puts("PASS: extras keep the choice, older keys carry over, wardrobe exit applies the confirmed one");
}
void checkGloves() {
    using namespace wardrobe;
    wchar_t dir[MAX_PATH]{};
    assert(GetTempPathW(MAX_PATH,dir) && GetTempFileNameW(dir,L"sbg",0,settingsPath));
    auto outfit=[](std::initializer_list<std::pair<unsigned,unsigned>> gloves) {
        Outfit o; o.add(0x70d4be6a,11); o.add(0xd7c6badd,12);
        for(auto g:gloves) o.add(g.first,g.second);
        return o;
    };
    const Outfit bare=outfit({}), stock=outfit({{0xeabe0032,7}}), modded=outfit({{0xeabe0032,9},{0xbf41715d,5},{0x8947a41c,6}});
    assert(bare.id()==stock.id() && bare.id()==modded.id() && bare.legacyId()==bare.id());
    assert(stock.legacyId()!=bare.id() && modded.legacyId()!=stock.legacyId());
    auto see=[](Character& c,const Outfit& o) { c.outfit=0; c.overrideStyle=-1; lastLegacy=o.legacyId(); bindOutfit(c,o.id()); return c.style(); };
    Character c=characters[1]; c.choice=2;
    assert(writeChoice(c,stock.legacyId(),7));      // saved by 1.7 with gloves on
    assert(see(c,stock)==7 && see(c,modded)==7 && see(c,bare)==7);
    assert(readChoice(c,stock.legacyId())==7);      // left for a downgrade
    saveOutfit(c,4);
    assert(see(c,stock)==4);                        // newer choice wins
    saveOutfit(c,0);
    assert(see(c,stock)==2 && see(c,bare)==2);      // Default is not undone by the old key
    Character d=characters[1]; d.choice=3;
    assert(writeChoice(d,bare.id(),5) && see(d,stock)==5);
    assert(DeleteFileW(settingsPath)); settingsPath[0]=0;
    puts("PASS: gloves leave the outfit key unchanged, older keys carry over, newer choices win");
}
// Two plugins share one block: Stash Bags in slot 1, Gloves in slot 2.
void checkRows() {
    using namespace wardrobe;
    View v{}; v.watchIndex=5; v.cursor=5;
    auto beat=[&](int s){shared().alive[s].store(GetTickCount64());};
    auto& route=pad::state;
    bool mine=false;
    pad::set(pad::Off); pad::event.store(Key::None);
    beat(2); enter(v,mine);
    assert(!mine && route.load()==pad::Last && nextSlot(1)==2 && previousSlot(2)==1);
    route.store(pad::Focus|1<<8); pad::event.store(Key::Down);
    assert(enter(v,mine)==Key::Down && mine);
    leave(false,true,Key::Select); assert(route.load()==(pad::List|1<<8));
    leave(true,false,Key::Down); assert(route.load()==(pad::Focus|2<<8));
    pad::event.store(Key::Select);
    assert(enter(v,mine)==Key::None && !mine && pad::event.load()==Key::Select);  // not ours to take
    v.cursor=3; enter(v,mine); assert(route.load()==pad::Off); v.cursor=5;
    route.store(pad::Focus|2<<8); shared().alive[2].store(0);
    enter(v,mine); assert(!(route.load()>>8));                                    // the other plugin vanished
    route.store(pad::Focus|1<<8); leave(true,false,Key::Down); assert(route.load()==pad::Last);
    route.store(pad::Focus|1<<8); leave(true,false,Key::Up); assert(route.load()==pad::Last);
    pad::set(pad::Off); pad::event.store(Key::None); shared().alive[1].store(0);
    puts("PASS: two extra rows, one input owner, missing neighbour");
}
int main(int n,char** argv){
    checkStyle();
    checkOutfits();
    checkGloves();
    checkExtras();
    checkRows();
    {
        using namespace wardrobe::preview;
        Actor pool[4]{};
        for(unsigned i=0;i<4;i++){
            pool[i].vt=1; pool[i].model=42; pool[i].type=3;
            pool[i].id=0x460000+i; pool[i].flags=1;
        }
        pool[1].flags=0;
        pool[0].model=7; pool[3].tileX=1;
        pool[2].x=.377f; pool[2].y=.085f;
        assert(findActor(pool,4,1)==2);
        pool[3].tileX=0;
        assert(findActor(pool,4,1)==-1);
        pool[3].id=0; pool[2].flags=0;
        assert(findActor(pool,4,1)==-1);
        pool[2].flags=1; pool[2].tileX=1; pool[2].x=-15.9f; pool[1].x=15.9f;
        assert(findActor(pool,4,1)==2);
        puts("PASS: visible wardrobe copy, ambiguous, hidden, stale and tile boundary");
    }
    if(n>1)checkRunner(argv[1]);
    checkPreview();
    checkPad();
    checkView();
    using namespace wardrobe;
    wchar_t tmp[MAX_PATH]{};
    assert(GetTempPathW(MAX_PATH,tmp) && GetTempFileNameW(tmp,L"sbs",0,settingsPath));
    bindOutfit(characters[1],99);
    characters[1].choice=2;
    selector.step(4,1,Key::None);
    selector.step(4,1,Key::Down);
    assert(selector.mode==Selector::Mode::Focus);
    selector.step(4,1,Key::Select);
    selector.step(4,1,Key::Down);
    assert(selector.draft==3 && characters[1].choice==2);
    selector.step(4,1,Key::Back);
    assert(characters[1].choice==2 && selector.mode==Selector::Mode::Focus);
    selector.step(4,1,Key::Select);
    selector.step(4,1,Key::Up);
    selector.step(4,1,Key::Select);
    assert(characters[1].style()==1 && characters[1].choice==2 && characters[0].choice==0);
    bindOutfit(characters[1],0);
    assert(DeleteFileW(settingsPath));
    settingsPath[0]=0;
    selector.step(0,0,Key::None);
    assert(selector.mode==Selector::Mode::Stock);
    selector.step(1,0,Key::Down);
    selector.step(2,0,Key::Down);
    selector.step(3,0,Key::Down);
    selector.step(4,0,Key::Down);
    assert(selector.mode==Selector::Mode::Stock);
    selector.step(4,0,Key::Down);
    assert(selector.mode==Selector::Mode::Focus);
    selector.step(4,0,Key::Select);
    selector.step(4,0,Key::Up);
    assert(selector.draft==count-1);
    selector.step(4,0,Key::Down);
    assert(selector.draft==0);
    selector.step(4,0,Key::Back);
    selector.step(4,0,Key::Up);
    assert(selector.mode==Selector::Mode::Stock);
    puts("PASS: focus, cancellation, confirmation, character switch");

    Ped ped{1,42};
    auto& l=characters[1];
    auto& j=characters[0];
    syncStyle(j,ped,0);
    assert(!calls);
    l.choice=12;
    syncStyle(l,ped,0);
    assert(calls==1 && received==0xA491D273 && !l.rejected);
    observeBag(l,ped);
    assert(l.lastBag==4 && calls==1);
    setChoice(j,6);
    assert(calls==1);
    syncStyle(j,ped,10);
    assert(calls==2 && received==0x5817D454);
    setChoice(l,0);
    syncStyle(l,ped,20);
    syncStyle(l,ped,999);
    assert(calls==3 && !received);
    reject=true;
    setChoice(j,8);
    syncStyle(j,ped,30);
    assert(j.rejected && j.applied==6);
    reject=false;
    syncStyle(j,ped,1600);
    assert(!j.rejected && j.applied==8);
    for(int i=1;i<count;++i){
        setChoice(l,i);
        syncStyle(l,ped,1700+i);
        assert(received==appearances[i]);
        assert(carriedStyle(ped)==4);
    }
    puts("PASS: ped arguments, all styles, switching, reset, rejection, retry and existing bag reads");
}
