#pragma once
#include "review.hpp"
#include "../widgets/art.hpp"
namespace rez {struct FontSet;}
namespace destruction {
void Fonts(FontSet&);
class Menu {
public:
    float x=0,y=0;
    bool close=false,minimised=false;
    Box Window() const {return fullScreen;}
    bool Start(Gpu&);
    void Draw(Canvas);
    void Command(const std::vector<std::string>&);
private:
    Gpu* renderer=nullptr;
    int shader=-1;
    Art art[6][5];
    std::string login[2],notice;
    float launch=-1,noticeTime=0;
    enum class Page {Login,Cards,Products};
    enum class Modal {None,Detail,Player,Busy};
    Page page=Page::Login,last=Page::Login;
    Modal mode=Modal::None;
    float age=10,modalAge=0,gridOffset=0,listOffset=0;
    int game=0,product=0,pinned=0,order[6]={0,1,2,3,4,5};
    bool confirm=false,fromDetails=false;
    Review film;
    int reel=-1,scene=0;
    float time=0,controls=0,zoom=0;
    bool paused=false,large=false,muted=false;
    ImVec2 previous{};
    Box fullScreen{0,0,880,550};
    void Switch(Page);
    void SetModal(Modal);
    void Home(Canvas);
    void Cards(Canvas,float);
    void Products(Canvas,float);
    void Detail(Canvas);
    void OpenVideo(int);
    void Player(Canvas);
    void Progress(Canvas);
    void Back();
    void Notify(const std::string&);
};
}
