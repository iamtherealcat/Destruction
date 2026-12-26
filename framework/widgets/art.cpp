#include "art.hpp"

namespace destruction {
void Promo(Canvas c) {
    constexpr Box box{10,55,425,485};
    c.Fill(box,card,9);
    c.Text(20,73,"@2022-2025",gray,Label);
    {
        Clip masked(c,box);
        auto p=masked.At(110,155);
        p.Fill({0,0,510,400},hex(0x1d1d23),16);
        p.Fill({8,8,494,385},card,10);
        p.Ring(44,42,11.5f,white,11);
        p.Text(91,35,"Aimbot / General",white,Bold);
        p.Text(91,50,"Customize the aimbot to accurately hit the enemy",gray,Small);
        p.Fill({17,76,54,54},hex(0x1f1f26),5);
        p.Line(36,103,52,103,white,1.5f); p.Line(44,95,44,111,white,1.5f);
        p.Ring(44,103,2.4f,card,1.6f);
        static constexpr auto shield=Outline(1.7f,"M2 5Q8 5 12 2Q16 5 22 5Q23 19 12 22Q1 19 2 5Z");
        p.Symbol(44,157,shield,gray,18);
        p.Ring(44,211,7.5f,gray,1.3f);
        p.Frame({37,258,14,13},gray,2);p.Line(37,263,51,263,gray);
        p.Line(41,255,41,260,gray); p.Line(47,255,47,260,gray);
        p.Symbol(44,318,icon::cross,gray,15);
        p.Fill({90,76,290,245},hex(0x1c1c23),4);
        p.Fill({90,76,290,34},hex(0x21212a),4);
        p.Text(100,94,"General",white,Regular);
        const char* labels[]={"Enable aimbot","Silent aim","Max. distance","Field of view","Autoshoot","Enable teammates","Bone selection"};
        for(int i=0;i<7;i++)
            p.Text(102,130+26.5f*i,labels[i],i==2||i==3||i==6?gray:white,Small);
        p.Text(252,183,"1500, 3000",white,Small,1);
        p.Text(252,210,"19.21°",white,Small,1);
        p.Text(112,318,"Head, neck, chest",white,Small);
        p.Fill({279,176,90,14},blue,7);
        p.Fill({262,202,34,14},blue,7);
        p.Disc(286,183,5,white);p.Disc(289,209,5,white);
        p.Gradient({0,102,325,238},none,card,0,0,1);
        p.Fill({0,340,325,41},card);
    }
    c.Text(222,486,"MAKE YOUR GAME EASIER WITH US",white,Header,.5f);
    c.Text(222,505,"WE ARE ALWAYS IMPROVING OUR DESIGN FOR YOUR SAFETY.",gray,Bold,.5f);
    c.Frame(box,line,9);
}
void VideoIcon(Canvas c,Box b,float r) {
    const auto mid=b.Center();
    float hover=c.Ease(c.Id("videoLight"),float(c.Hot(b)),14);
    c.Disc(mid.x,mid.y,r+2*hover,mix(hex(0x16161b,.83f),hex(0x20202c,.98f),hover));
    c.Symbol(mid.x,mid.y,icon::video,mix(blue,white,hover),r*.64f);
}
float Badge(Canvas c,float x,float y,const char* text,bool compact) {
    const int font=compact?Micro:Bold;
    const float w=c.Width(text,font)+24,h=compact?26.f:37.f;
    c.Fill({x,y,w,h},hex(0x20202b),4);
    c.Text(x+w*.5f,y+h*.5f,text,hex(0x7780ea),font,.5f);
    return x+w+(compact?14.f:11.f);
}
}
