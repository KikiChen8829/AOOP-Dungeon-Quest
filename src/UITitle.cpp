#include "UI.h"
#include "Art.h"
#include <cmath>
#include "UIColors.h"
using namespace UIColors;
using K = sf::Keyboard;

void UI::title() {
    float time=clock.getElapsedTime().asSeconds();
    int bob=int(4*std::sin(time*3));
    // Cream sky and candy-striped towers.
    for (int i=1;i<64;i++) {
        int x=i*127%1040,y=i*i*13%334;
        int r=(i+int(time*3))%6==0?5:2;
        box(x-r,y,2*r+2,2,i%2?0xf6b353:0xe6b4dc);
        box(x,y-r,2,2*r+2,i%2?0xf6b353:0xe6b4dc);
    }
    for (int side : {0,1}) {
        int x=side?881:47;
        for (int i=0;i<4;++i) {
            int cx=side?810+i*56:42+i*56;
            box(cx,212+i%2*14,90,24,0xffc5eb);
            box(cx+17,200+i%2*14,48,12,0xffdef1);
        }
        box(x,207,112,208,0x8050bb);
        for (int i=0;i<6;++i) {
            box(x,227+32*i,112,5,0x663da6);
            box(x+12+i%2*56,211+32*i,5,16,0x663da6);
        }
        for (int i=0;i<10;++i)
            box(x+50-7*i,99+i*11,12+i*14,11,i%2?0xff5aa7:0xff9abe);
        box(x-16,204,144,12,0xffe3f5);
        sprite(Art::star,x+32,58+bob,4);
        sprite(Art::heart,x+32,254-bob,4);
    }
    box(0,398,1040,242,0xfff6e5);
    box(0,392,1040,10,0x78ffe1);
    for (int i=0;i<26;++i) {
        box(40*i,402,39,9,0x40b6d2);
        box(40*i+8,411,20,5,0x40b6d2);
        box(40*i+12,416,12,4,0x40b6d2);
    }
    for (int x : {80,928}) {
        sprite(Art::star,x,510+bob,3);
        sprite(Art::heart,x,447-bob,3);
    }
    sprite(Art::knight,460,270+bob,10);
    sprite(Art::slime,234,306-bob,7);
    sprite(Art::king,726,294+bob,8);
    sprite(Art::bat,348,234-bob,5);
    sprite(Art::bat,636,234+bob,5);
    text(520,66,"勇者是隻貓",66,0xffacd2,true);
    text(520,62,"勇者是隻貓",66,0x462567,true);
    box(363,168,314,57,0x45216e);
    box(373,162,294,67,0x45216e);
    text(520,170,"糖  果  城  堡",32,mint,true);
    sprite(Art::star,380,184,2);
    sprite(Art::star,636,184,2);
    button(374,453,292,54,"Enter    開始冒險",K::Enter,gold);
    button(303,538,158,42,"F1   操作說明",K::F1,mint);
    button(473,538,126,42,sound?"F2   靜音":"F2   開聲",K::F2,gray);
    button(611,538,126,42,"Esc   離開",K::Escape,gray);
}
