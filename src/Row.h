#pragma once
#include "WardrobeRows.h"
struct RowArt {
    static constexpr int images=2*count+1;
    int textures[images]{};
    bool loaded=false;
    void load() {
        if(loaded) return;
        for(int i=0;i<images;++i) {
            char name[48];
            std::snprintf(name,sizeof(name),"StashBagUI/row%d.png",i-1);
            textures[i]=createTexture(name);
        }
        loaded=true;
    }
} art;
void paint(const View& v) {
    const Place p=place(v);
    const bool focus=p.focus && selector.mode!=Selector::Mode::Stock;
    art.load();
    int which=focus?1+selector.draft+(selector.mode==Selector::Mode::List?count:0):0;
    if(art.textures[which]>=0) {
        drawImage(art.textures[which],p.x,p.top,p.width,p.height,1.f);
        return;
    }
    if(focus) drawRect(p.x,p.top,p.width,p.height,0xfffffff5);
    unsigned ink=focus?0x252533ff:0xffffffff;
    drawText("Stash Bags",p.x+p.width*.033f,p.top+p.height*.20f,p.height*.39f,ink,0);
    if(focus) {
        char style[40]="Default";
        if(selector.draft) std::snprintf(style,sizeof(style),"%02d / %02d",selector.draft,count-1);
        drawText(style,p.x+p.width*.967f,p.top+p.height*.20f,p.height*.39f,ink,2);
    }
}
