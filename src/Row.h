#pragma once
// Build 1794606036. Refresh the game's own Watches visuals. The controller
// keeps its real cursor and the game still owns all icons and localization.
struct WatchStyle {
    Addr node;
    unsigned selected,normal;
    Addr expected;
    bool apply(bool dim,void (*refresh)(Addr,bool)) const {
        auto key=reinterpret_cast<volatile LONG*>(node+0x12c);
        if(dim && value<Addr>(node+0x88)==expected) return true;
        if(!dim && value<Addr>(node+0x88)!=expected) return true;
        if(dim) {
            if(unsigned(InterlockedCompareExchange(key,LONG(normal),LONG(selected)))!=selected) return false;
            refresh(node,false);
            InterlockedCompareExchange(key,LONG(selected),LONG(normal));
        } else refresh(node,false);
        return (value<Addr>(node+0x88)==expected)==dim;
    }
};
bool styleWatches(const View& v,bool dim) {
    if(v.cursor!=v.watchIndex || !v.watches || !v.jewelry) return false;
    uint64_t sig;
    if(!readGame(0x669ef0,sig) || sig!=0xd38928ec83485356ull ||
       !readGame(0x669f90,sig) || sig!=0x4853575656415741ull ||
       !readGame(0x4b40,sig) || sig!=0x5355575656415741ull ||
       !readGame(0x4d9dab0,sig) || sig!=0x2a751049ff018b48ull) return false;
    preview::Guard lock;
    Addr base=Addr(getGameBase());
    WatchStyle pair[2]={{0,0x4f96f920,0xd8b16220,0},{0,0x21124c9d,0x0cfb5798,0}};
    for(unsigned i=0;i<2;i++) {
        auto& s=pair[i];
        s.node=child(v.watches,3*i);
        Addr ref=child(v.jewelry,3*i);
        Addr vt=base+(i?0x61a2c90:0x61a0f90);
        if(!s.node || !ref || value<Addr>(s.node)!=vt || value<Addr>(ref)!=vt ||
           value<Addr>(s.node+0x70)!=v.watches || value<Addr>(ref+0x70)!=v.jewelry ||
           value<unsigned>(s.node+0x12c)!=s.selected || value<unsigned>(ref+0x12c)!=s.normal)
            return false;
        s.expected=value<Addr>(ref+0x88);
        if(!s.expected) return false;
    }
    auto refresh=preview::game<void(*)(Addr,bool)>(0x669ef0);
    bool bg=pair[0].apply(dim,refresh);
    bool text=pair[1].apply(dim,refresh);
    if(dim && (!bg || !text)) {
        for(auto& s:pair) s.apply(false,refresh);
        return false;
    }
    return bg && text;
}
struct RowArt {
    int textures[33]{};
    bool loaded=false;
    void load() {
        if(loaded) return;
        for(int i=0;i<33;++i) {
            char name[48];
            std::snprintf(name,sizeof(name),"StashBagUI/row%d.png",i-1);
            textures[i]=createTexture(name);
        }
        loaded=true;
    }
} art;
void paint(const View& v) {
    const Box& last=v.rows[v.watchIndex];
    float x=last.left/v.width, width=last.width/v.width;
    float pitch=(last.top-v.rows[0].top)/float(v.watchIndex);
    float height=last.height/v.height, top=(last.top+pitch)/v.height;
    bool focus=selector.mode!=Selector::Mode::Stock;
    static bool wasFocused=false;
    bool styled=false;
    if(focus || wasFocused) styled=styleWatches(v,focus);
    if(focus!=wasFocused) logLine(styled?"Stash Bag: native Watches style refreshed":"Stash Bag: native Watches style unavailable");
    wasFocused=focus;
    if(focus && !styled) {
        drawRect(x,last.top/v.height,width,height,0x282838ff);
        drawText("Watches",x+width*.033f,last.top/v.height+height*.20f,height*.39f,0xffffffff,0);
    }
    // The native rows overlap by the separator's height. Suppress the
    // divider on either edge of the current highlight.
    if(!focus && v.cursor!=v.watchIndex) drawRect(x,top,width,1.f/v.height,0xffffff49);
    if(focus) drawRect(x,last.top/v.height,width,1.f/v.height,0xffffff49);
    art.load();
    int which=focus?1+selector.draft+(selector.mode==Selector::Mode::List?count:0):0;
    if(art.textures[which]>=0) {
        drawImage(art.textures[which],x,top,width,height,1.f);
        return;
    }
    if(focus) drawRect(x,top,width,height,0xfffffff5);
    unsigned ink=focus?0x252533ff:0xffffffff;
    drawText("Stash Bags",x+width*.033f,top+height*.20f,height*.39f,ink,0);
    if(focus) {
        char style[40]="Default";
        if(selector.draft) std::snprintf(style,sizeof(style),"%02d / %02d",selector.draft,count-1);
        drawText(style,x+width*.967f,top+height*.20f,height*.39f,ink,2);
    }
}
