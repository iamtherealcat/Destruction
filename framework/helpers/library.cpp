#include "../headers/menu.hpp"
#include "../settings/products.hpp"
namespace destruction {
namespace {
float ScrollBar(Canvas c,float height,float& saved,float age) {
    constexpr Box view{10,55,860,485};
    const auto id=c.Id("wheel");
    if(age<=c.ctx->dt+.0001f)c.ScrollTo(id,saved);
    float v=c.Scroll(id,view,height,76);
    const float limit=height-view.h;
    const Box bar{860,55+225*unit(v/limit),10,260};
    if(c.Drag(c.Id("scrollbar"),{853,55,24,485})) {
        if(ImGui::IsMouseClicked(0))c.Set(c.Id("grip"),bar.Has(c.Mouse())?c.Mouse().y-bar.y:130);
        v=limit*unit((c.Mouse().y-55-c.Get(c.Id("grip")))/225);
        c.ScrollTo(id,v);
    }
    c.Fill(bar,blue,4);
    saved=std::clamp(v,0.f,limit);
    return v;
}
}
void Menu::Cards(Canvas c,float t) {
    float offset=ScrollBar(c,562,gridOffset,t);
    Clip mask(c,{10,55,840,485});
    int pin=-1;
    for(int j=0;j<6;j++){
        int id=order[j];
        auto tile=mask.In(id);
        float start=ease::outQuint((t-.05f*j)/.83f);
        const float x0=tile.Go(tile.Id("x"),10+283.5f*(j%3),{.46f,ease::standard});
        const float y0=tile.Go(tile.Id("y"),55+286.f*(j/3),{.46f,ease::standard});
        auto w=tile.At(x0,y0-offset+475*(1-start)).Fade(smooth(start*1.6f)).Moving(start<1).Dead(start<.85f);
        constexpr Box face{0,0,273,276},badge{238,15,20,20};
        const bool active=w.Hot(face)&&!w.Hot(badge);
        float hot=w.Ease(w.Id("highlight"),float(active),12);
        const bool locked=id>2;
        ImU32 accent=locked?hex(0xf05764):blue;
        w.Gradient(face,card,mix(card,accent,hot*.2f),9,0,1);
        w.Frame(face,alpha(accent,.24f*hot),9);
        w.Text(15,22,names[id],white,Bold);
        float rank=w.Ease(w.Id("pinned"),float(pinned==id),13);
        w.Fill(badge,mix(hex(0x202026),accent,rank),5);
        w.Symbol(248,25,icon::pin,mix(white,black,rank),11+2*w.Ease(w.Id("magnify"),float(w.Hot(badge)),17));
        if(w.Click(w.Id("pin"),badge))pin=j;
        const Art& figure=art[id][0];
        float ht=222+12*hot,wd=ht*figure.w/figure.h;
        {
            Clip edge(w,face);
            auto quad=edge.Make({(273-wd)*.5f,53-5*hot,wd,ht},0,shader);
            quad.texture[0]=figure.id;
            edge.Effect(quad.Set(0,hot));
        }
        w.Text(256,255,"0.46.7",alpha(gray,1-hot),Footer,1);
        if(hot>.01f) {
            Box btn{15,220+16*(1-hot),243,40};
            w.ctx->gpu->Snapshot(w.dl,8*w.z);
            w.Fade(hot).Glass(btn,mix(hex(0x21212a,.82f),alpha(accent,.63f),.15f),6);
            w.Text(136.5f,btn.y+20,locked?"PURCHASE A SUBSCRIPTION":"PRODUCT",alpha(white,hot),Tag,.5f);
        }
        if(w.Click(w.Id("choose"),face)){
            if(locked)Notify("Subscription required");
            else {game=id;Switch(Page::Products);}
        }
    }
    if(pin>=0){
        if(pinned==order[pin])pinned=-1;
        else {pinned=order[pin];std::swap(order[0],order[pin]);}
    }
}
void Menu::Products(Canvas c,float t) {
    float offset=ScrollBar(c,730,listOffset,t);
    Clip mask(c,{10,55,840,485});
    for(int i=0;i<4;i++) {
        float start=ease::outQuint((t-.065f*i)/.74f);
        auto p=mask.In(i).At(10,55+185*i-offset+460*(1-start)).Moving(start<1).Dead(start<.85f);
        constexpr Box row{0,0,840,175},vid{535,25,280,125};
        float k=p.Ease(p.Id("hover"),float(p.Hot(row)),13);
        p.Fill(row,mix(card,hex(0x1b1b20),k),10);
        p.Fill({0,6,4,163},alpha(blue,k),2);
        auto w=p.At(15+4*k,0);
        w.Text(0,23,products[game][i],white,Header);
        int rowNo=0;
        for(auto& text:w.Wrap(describe[i],495,Footer)){
            if(rowNo>=2)break;
            w.Text(0,44+13.f*rowNo++,text,gray,Footer);
        }
        float left=Badge(w,0,76,status[i]);
        left=Badge(w,left,76,category[i]);
        Badge(w,left,76,"DMA");
        float startText=w.Text(0,154,"Last update:",gray,Footer);
        w.Text(startText+7,154,update[i],white,Footer);
        p.Fill(vid.Grow(10),hex(0x1f1f25),6);
        art[game][2+i%3].Cover(p,vid,4,1+.03f*k,.5f,hex(0xffffff,.82f));
        VideoIcon(p,vid,20);
        if(p.Click(p.Id("video"),vid)){product=i;OpenVideo(i);}
        if(p.Click(p.Id("description"),row)){product=i;confirm=false;SetModal(Modal::Detail);}
    }
}
void Menu::Detail(Canvas c){
    float glide=ease::outQuint(modalAge/.52f);
    auto pane=c.At(115,120+375*(1-glide)).Fade(smooth(modalAge*5)).Moving(glide<1).Dead(modalAge<.12f);
    constexpr Box box{0,0,650,310};
    if(pane.live && ImGui::IsMouseClicked(0)&&!box.Has(pane.Mouse())){Back();return;}
    pane.Fill(box,card,11);
    pane.Shadow(box,10,26,hex(0x09090d,.42f));
    art[game][1].Cover(pane,{15,15,160,215},10);
    pane.Fill({190,15,26,26},line,4);
    pane.Symbol(203,28,icon::back,white,11);
    if(pane.Click(pane.Id("close"),{190,15,26,26})){Back();return;}
    pane.Text(231,20,game==0?"PUBG 0.25.7":game==1?"VALORANT 0.25.7":"APEX 0.25.7",white,Bold);
    pane.Text(231,38,products[game][product],gray,Tag);
    float l=Badge(pane,414,15,status[product],true);
    l=Badge(pane,l,15,category[product],true);
    Badge(pane,l,15,"DMA",true);
    pane.Fill({190,56,445,1},line);
    const Box toggle{190,72,445,30};
    pane.Fill(toggle,hex(0x21212a),4);
    pane.Disc(207,87,5,blue);pane.Text(207,87,"!",card,Micro,.5f);
    pane.Text(225,87,"Confirm local preview",white,Footer);
    if(pane.Click(pane.Id("preview"),toggle))confirm=!confirm;
    float tick=pane.Go(pane.Id("toggle"),float(confirm),{.2f,ease::standard});
    pane.Fill({602,80,25,14},mix(line,hex(0x343959),tick),5);
    pane.Disc(609+11*tick,87,4.7f,mix(gray,blue,tick));
    for(int j=0;j<3;j++){
        auto item=pane.In(j);
        Box b{190+153.f*j,117,138,68};
        art[game][2+j].Cover(item,b,6);
        VideoIcon(item,b,15);
        if(item.Click(item.Id("clip"),b))OpenVideo(j);
    }
    const char* text="Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit.";
    float top=204;
    for(auto& s:pane.Wrap(text,445,Small)){pane.Text(190,top,s,gray,Small);top+=12;}
    const Box left{15,245,160,50},right{190,245,445,50};
    pane.Fill(left,line,5);
    pane.Shadow({31,261,18,18},9,7,alpha(blue,.33f));pane.Disc(40,270,10,hex(0x393e68));
    pane.Symbol(40,270,icon::play,blue,11);
    pane.Text(80,262,"VIDEO REVIEW",white,Bold);pane.Text(80,277,"WATCH VIDEO",gray,Micro);
    if(pane.Click(pane.Id("review"),left))OpenVideo(0);
    pane.Fill(right,mix(blue,hex(0x8290ff),pane.Ease(pane.Id("hover"),float(pane.Hot(right)),15)),5);
    pane.Text(412.5f,270,"INJECT",black,Label,.5f);
    if(pane.Click(pane.Id("start"),right)){
        if(confirm) SetModal(Modal::Busy);else Notify("Confirm local preview first");
    }
}
void Menu::Progress(Canvas c){
    float angle=modalAge*185;
    c.Ring(440,275,49,alpha(blue,.38f),1);
    for(int k=0;k<2;k++)c.Arc(440,275,49,angle+k*180,angle+k*180+106+24*sinf(modalAge*3),blue,4);
    c.Text(440,436,"INJECT THE PRODUCT INTO THE GAME, DO NOT CLOSE THE LAUNCHER",white,Bold,.5f);
    if(modalAge>=4.05f){SetModal(Modal::None);Notify("Preview completed");}
}
}
