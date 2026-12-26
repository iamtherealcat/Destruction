#include "../headers/menu.hpp"
namespace destruction {
void Menu::OpenVideo(int index){
    fromDetails=mode==Modal::Detail;
    reel=game==0?(index%2==0?0:2):game==1?1:-1;
    scene=index%3;
    large=paused=false;
    time=0;controls=1.65f;
    SetModal(Modal::Player);
}
void Menu::Player(Canvas c) {
    auto io=c.Mouse();
    float dt=c.ctx->dt;
    if(previous.x!=io.x||previous.y!=io.y)controls=1.5f;
    previous=io;controls-=dt;
    const float duration=film.Duration(reel);
    if(!paused) time=fmodf(time+dt,duration);
    float t=ease::outQuint(modalAge/.42f);
    Box rect=lerp(Box{115,95+310*(1-t),650,360},Box{-x,-y,c.ctx->size.x/c.z,c.ctx->size.y/c.z},zoom);
    auto v=c.At(rect.x,rect.y).Fade(smooth(modalAge*6)).Moving(t<1||zoom>0);
    Box player{0,0,rect.w,rect.h};
    if(ImGui::IsMouseClicked(0)&&modalAge>.12f&&!player.Has(v.Mouse())){Back();return;}
    v.Fill(player,black,13*(1-zoom));
    if(zoom>.001f){
        float w=std::min(rect.w,rect.h*16/9),h=std::min(rect.h,rect.w*9/16);
        v=v.At((rect.w-w)*.5f,(rect.h-h)*.5f);
        player.w=w;player.h=h;
    }
    const float width=player.w,height=player.h;
    const auto frame=reel<0?ImTextureID{}:film.Frame(*renderer,reel,time);
    if(frame)v.Image(frame,player,13*(1-zoom));
    else {
        const int cur=(int(time/5)+scene)%3;
        float slide=fmodf(time,5.f)/5.f;
        art[game][2+cur].Cover(v,player,13*(1-zoom),1+.09f*slide,slide);
        if(slide>.85f)art[game][2+(cur+1)%3].Cover(v.Fade(smooth((slide-.85f)/.15f)),player,13*(1-zoom));
    }
    const Box bar{15,height-70,width-30,55};
    const bool show=controls>0||paused||v.Hot(bar)||v.ctx->active;
    float blend=smooth(v.Tween(v.Id("tools"),show,.12f,.25f));
    if(blend>.005f){
        auto row=v.At(bar.x,bar.y+7*(1-blend)).Fade(blend).Dead(blend<.3f);
        row.ctx->gpu->Snapshot(row.dl,8*v.z);
        row.Glass({0,0,bar.w,55},hex(0x101014,.8f),6);
        float extent=bar.w-30;
        if(row.Drag(row.Id("scrub"),{10,3,extent+10,23}))time=duration*unit((row.Mouse().x-15)/extent);
        row.Fill({15,15,extent,4},hex(0x040408,.75f),2);
        row.Fill({15,15,extent*time/duration,4},blue,2);
        row.Disc(15+extent*time/duration,17,4,white);
        if(paused)row.Symbol(20,39,icon::play,white,13);
        else {row.Fill({16,34,3,10},white);row.Fill({21,34,3,10},white);}
        if(row.Click(row.Id("play"),{5,27,31,26}))paused=!paused;
        int now=int(time),total=int(ceilf(duration));
        row.Text(40,39,Format("%d:%02d / %d:%02d",now/60,now%60,total/60,total%60),white,Small);
        row.Symbol(bar.w-50,39,icon::volume,white,13);
        if(muted)row.Line(bar.w-56,32,bar.w-43,45,white,1.4f);
        if(row.Click(row.Id("mute"),{bar.w-65,26,30,28}))muted=!muted;
        row.Symbol(bar.w-21,39,icon::expand,white,12);
        if(row.Click(row.Id("expand"),{bar.w-35,25,32,30})) large=!large;
    }
    if(ImGui::IsKeyPressed(ImGuiKey_Space,false))paused=!paused;
    if(ImGui::IsKeyPressed(ImGuiKey_F,false))large=!large;
    if(v.Hot(player)&&!v.Hot(bar)&&ImGui::IsMouseDoubleClicked(0)){large=!large;paused=!paused;}
    else if(v.Click(v.Id("toggle"),player))paused=!paused;
}
}
