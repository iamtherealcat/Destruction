#include "headers/menu.hpp"
#include "headers/host.hpp"
#include "data/ids.h"
#include "settings/products.hpp"
namespace destruction {
void Fonts(FontSet& f){
    f.gamma=.84f;
    f.Add(Small,FONT_400,10);
    f.Add(Label,FONT_500,11.5f);
    f.Add(Bold,FONT_700,10.6f);
    f.Add(Header,FONT_700,12);
    f.Add(Title,FONT_900,18.8f,1.14f);
    f.Add(Sub,FONT_500,14,3.3f);
    f.Add(Tag,FONT_600,10.5f);
    f.Add(Footer,FONT_500,11);
    f.Add(Micro,FONT_700,9);
    f.Add(Regular,FONT_400,10.7f);
}
bool Menu::Start(Gpu& g){
    renderer=&g;
    if(!g.AddShader("person",ResourceText(300)))return false;
    shader=g.Shader("person");
    for(int k=0;k<6;k++)for(int j=0;j<5;j++) {
        auto& a=art[k][j];
        a.id=g.Load(Resource(200+k*10+j),&a.w,&a.h);
        if(!a.id){g.error="Missing artwork";return false;}
    }
    if(!film.Start()){g.error="Invalid review clip";return false;}
    return true;
}
void Menu::Command(const std::vector<std::string>& v){
    if(v.size()>2 && v[0]=="window"){x=float(atof(v[1].c_str())); y=float(atof(v[2].c_str()));}
}
void Menu::Switch(Page next){
    if(next==page)return;
    last=page;page=next;age=0;
    if(next==Page::Products)listOffset=0;
}
void Menu::SetModal(Modal m){
    mode=m;modalAge=0;
}
void Menu::Back(){
    if(mode==Modal::Player && large){large=false;return;}
    if(mode==Modal::Player && fromDetails)SetModal(Modal::Detail);
    else if(mode!=Modal::None)SetModal(Modal::None);
    else if(page==Page::Products)Switch(Page::Cards);
    else if(page==Page::Cards)Switch(Page::Login);
    else launch=-1;
}
void Menu::Notify(const std::string& msg){notice=msg;noticeTime=1.65f;}
void Menu::Home(Canvas c){
    Promo(c);
    // Faint grid of lights behind the form.
    for(int i=0;i<5;i++)for(int j=0;j<5;j++) {
        float a=.009f+.012f*(.5f+.5f*sinf(float(c.ctx->clock)*1.5f+i*.65f+j*.52f));
        c.Disc(480+i*80.f,45+j*80.f,2,alpha(white,a));
    }
    c.Text(657.5f,166,"AUTORIZATION",white,Title,.5f);
    c.Text(657.5f,189,"GLAD TO SEE YOU AGAIN",gray,Sub,.5f);
    for(int k=0;k<2;k++) {
        auto w=c.In(k);
        Box b{545,300+50.f*k,225,40};
        float glow=w.Ease(w.Id("glow"),float(w.Hot(b)),15);
        w.Fill(b,mix(hex(0x1b1b20),hex(0x1e1e25),glow),4);
        if(w.Press({b.x,b.y,40,b.h}))ImGui::SetKeyboardFocusHere();
        w.Field(w.Id("field"),{585,b.y,175,40},login[k],k?"License key":"Username",white,gray,Label,0,36);
        float focus=w.Ease(w.Id("focus"),float(ImGui::IsItemActive() || !login[k].empty()),17);
        w.Symbol(565,b.y+20,k?icon::shield:icon::user,mix(gray,blue,focus),14);
        w.Fill({545,b.y+39,225,1},hex(0x30303a));
        w.Fill({657.5f-112.5f*focus,b.y+39,225*focus,1},blue);
    }
    Box button{545,400,225,40};
    float hot=c.Ease(c.Id("launchGlow"),float(c.Hot(button)),15);
    float down=c.Ease(c.Id("down"),float(c.ctx->pressed==c.Id("launch")),23);
    c.Fill(button.Grow(-down),mix(blue,hex(0x8692ff),hot),4);
    c.Text(657.5f,420+down,"LAUNCH",black,Label,.5f);
    if(c.Click(c.Id("launch"),button)||(c.live && ImGui::IsKeyPressed(ImGuiKey_Enter,false)))launch=0;
    if(launch>=0) {
        float a=smooth(launch*5)*smooth((1.45f-launch)*3);
        auto toast=c.Fade(a).At(583,473+10*(1-a));
        toast.Fill({0,0,149,35},hex(0x1c1c21),17);
        toast.Disc(16,17,7,blue);
        toast.Text(16,17,"i",bg,Bold,.5f);
        toast.Text(33,17,"Account is confirmed",white,Small);
    }
    c.Text(455,524,"0.46.5",gray,Label);
    c.Symbol(852,524,icon::discord,white,15);
    if(c.Click(c.Id("social"),{835,507,35,34}))Notify("Discord  /  Offline preview");
}
void Menu::Draw(Canvas stage){
    const float dt=stage.ctx->dt;
    age+=dt;modalAge+=dt;noticeTime-=dt;
    if(launch>=0 && (launch+=dt)>=1.43f){Switch(Page::Cards);launch=-1; login[1].clear();}
    auto c=stage.At(x,y);
    if(mode==Modal::None && c.Drag(c.Id("drag"),{45,0,780,45})){
        x=std::clamp(x+c.Mouse().x-c.ctx->grab.x,0.f,std::max(0.f,c.ctx->size.x/c.z-880));
        y=std::clamp(y+c.Mouse().y-c.ctx->grab.y,0.f,std::max(0.f,c.ctx->size.y/c.z-550));
        c=stage.At(x,y);
    }
    if(ImGui::IsKeyPressed(ImGuiKey_Escape,false) || ImGui::IsMouseClicked(3) || ImGui::IsMouseClicked(1)) Back();
    if(mode!=Modal::Player)large=false;
    zoom=approach(zoom,large?1.f:0.f,18,dt);
    fullScreen=zoom>.001f || large?Box{0,0,c.ctx->size.x/c.z,c.ctx->size.y/c.z}:Box{x,y,880,550};
    c.Fill({0,0,880,550},bg,14);
    c.Fill({0,0,880,45},card,14,ImDrawFlags_RoundCornersTop);
    c.Fill({7,45,866,1},line);
    float h=c.Ease(c.Id("return"),float(page!=Page::Login&&c.Hot({0,0,45,45})),15);
    c.Ring(22.5f,23,5,alpha(white,1-h),5);
    c.Symbol(22.5f,23,icon::back,alpha(white,h),17);
    c.Text(45,23,"DESTRUCTION LOADER",white,Header);
    c.Symbol(855,22,icon::cross,mix(white,hex(0xff6368),c.Ease(c.Id("cross"),float(c.Hot({834,0,44,44})),14)),14);
    if(mode==Modal::None){
        if(c.Click(c.Id("quit"),{834,0,44,44}))close=true;
        if(c.Click(c.Id("back"),{0,0,44,44}))Back();
    }
    {
        Clip view(c,{1,46,878,498});
        float t=smooth(age/.28f);
        auto draw=[&](Page pg,float a,bool outgoing){
            auto part=view.In(int(pg)).Fade(a).Dead(outgoing||mode!=Modal::None||launch>=0||a<.6f);
            float motion=outgoing?1.0f:age;
            if(pg==Page::Login)Home(part.At(0,-12*(1-a)));
            else if(pg==Page::Cards) Cards(part,motion);
            else Products(part,motion);
        };
        if(t<1 && last!=page)draw(last,1-t,true);
        draw(page,t,false);
    }
    c.Frame({0,0,880,550},hex(0x25252b),14);
    if(mode!=Modal::None) {
        float shade=smooth(modalAge/.18f);
        c.Fill({0,0,880,550},alpha(bg,.78f*shade),14);
        if(mode==Modal::Detail) Detail(c);
        else if(mode==Modal::Player) Player(c);
        else Progress(c);
    }
    if(noticeTime>0) {
        auto note=c.Fade(smooth(noticeTime*4));
        float w=note.Width(notice,Footer)+40;
        note.Fill({440-w*.5f,496,w,34},hex(0x292931),17);
        note.Text(440,513,notice,white,Footer,.5f);
    }
}
}
