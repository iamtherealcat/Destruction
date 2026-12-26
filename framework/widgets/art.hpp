#pragma once
#include "../headers/canvas.hpp"
#include "../headers/shape.hpp"
namespace destruction {
using namespace rez;
constexpr auto blue=hex(0x6877ff),bg=hex(0x17171b),card=hex(0x19191e),line=hex(0x24242c),gray=hex(0x50505f);
enum Face {Small,Label,Bold,Header,Title,Sub,Tag,Footer,Micro,Regular};
namespace icon {
constexpr auto cross=Outline(2.4f,"M4 4L20 20M20 4L4 20");
constexpr auto user=Solid("M12 2A5 5 0 1 1 11.99 2Z M2 22C2 11 22 11 22 22Z");
constexpr auto shield=Solid("M3 5L12 1L21 5V13Q21 19 12 23Q3 19 3 13Z");
constexpr auto pin=Solid("M13 1L23 11L20 12L17 11L13 16L13 21L3 11L8 11L13 7L12 4Z M7 14L10 17L1 23Z");
constexpr auto back=Outline(2.2f,"M21 12H3M10 5L3 12L10 19");
constexpr auto play=Solid("M6 3L22 12L6 21Z");
constexpr auto video=Solid("M2 5H15V19H2Z M16 9L22 5V19L16 15Z");
constexpr auto expand=Outline(2.6f,"M3 9V3H9 M15 3H21V9 M21 15V21H15 M9 21H3V15");
constexpr auto volume=Shape{24,24,{{"M2 9H6L12 4V20L6 15H2Z"},{"M15 8Q19 12 15 16M18 5Q25 12 18 19",1.9f}}};
constexpr auto discord=Shape{24,24,{{"M1 18Q1 10 5 5L10 3L11 5H14L15 3L20 5Q23 11 23 18L17 21L15 18Q12 19 9 18L7 21Z"},
 {"M8.5 9A2 2.5 0 1 1 8.49 9Z M15.5 9A2 2.5 0 1 1 15.49 9Z",0,1,false,true}}};
}
struct Art {
    ImTextureID id{};
    int w=1,h=1;
    void Cover(Canvas c,Box b,float radius=0,float scale=1,float pan=.5f,ImU32 tint=white)const{
        float aspect=b.w*h/(b.h*w);
        float sx=std::min(1.f,aspect)/scale,sy=std::min(1.f,1/aspect)/scale;
        float u=(1-sx)*pan,v=(1-sy)*.38f;
        c.Image(id,b,radius,tint,{u,v},{u+sx,v+sy});
    }
};
void Promo(Canvas);
void VideoIcon(Canvas,Box,float);
float Badge(Canvas,float,float,const char*,bool compact=false);
}
