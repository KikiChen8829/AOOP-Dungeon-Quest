#include "UI.h"
#include "Art.h"
#include "Sound.h"
#include "UIColors.h"
#include <cmath>
using K = sf::Keyboard;
using std::to_string;
using namespace UIColors;

UI::UI(sf::RenderTarget& target,bool audio) : out(target), sound(audio) {
    if (sound) enableAudio(true);
    if (!font.loadFromFile("C:/Windows/Fonts/msjhbd.ttc") && !font.loadFromFile("C:/Windows/Fonts/msjh.ttc"))
        font.loadFromFile("C:/Windows/Fonts/msyh.ttc");
}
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
void UI::draw() {
    buttons.clear();
    box(0,0,1040,640,0xfff6e5);
    if (screen==Screen::Title) {
        title();
        return;
    }
    if (screen==Screen::Help) {
        box(124,32,792,566,0x493072);
        text(520,60,"冒險指南",32,gold,true);
        text(190,125,"HP 或倒數歸零即戰敗。R 重試本關，N 從第一層重新開始。",17,rose);
        text(190,175,"WASD 或方向鍵一步一格。找寶箱升級武器，拾取紅色藥水。");
        text(190,230,"碰到敵人進入回合戰。按空白鍵攻擊，敵人蓄力時按 G 格擋。");
        text(190,285,"H 補 45 點生命，不消耗回合。I 查看背包。Esc 暫停。");
        text(190,340,"擊敗所有守衛，走到右下角出口。換層恢復 25 點生命並提升防禦。");
        text(190,390,"撿小魚乾自動加 5 秒並蓄滿能量。也可揮劍三次蓄滿，按 F 打三倍傷害。",17,gold);
        text(190,420,"第六層清怪後，在出口擊敗虛空之王。",17);
        text(190,463,"滑鼠左鍵點地面自動行走，遇敵停下。點怪物揮劍，或點右側按鈕。",17,mint);
        button(390,520,260,44,"Enter    返回主選單",K::Enter,gold);
        return;
    }
    world();
    panel();
    if (screen==Screen::Play) return;
    buttons.clear(); // A modal blocks all controls behind it.
    box(135,180,530,280,gold);
    box(138,183,524,274,0x392259);
    if (screen==Screen::Bag) {
        auto& bag=game.player().inventory();
        text(400,210,"冒險背包",28,gold,true);
        text(400,275,"長劍  +"+to_string(bag.weapon())+"     攻擊加成 "+to_string(bag.weapon()*3),20,mint,true);
        button(239,322,322,42,"H   回血藥水 × "+to_string(bag.potions())+"    ( +45 HP )",K::H,rose);
        button(319,390,162,42,"I   關閉",K::I,gray);
    } else if (screen==Screen::Pause) {
        text(400,250,"暫停冒險",30,gold,true);
        button(194,340,150,45,"Esc   繼續",K::Escape,mint);
        button(359,340,247,45,"M   放棄本局並返回選單",K::M,gray);
    } else {
        bool win=screen==Screen::Win;
        text(400,245,win?"虛空之王已倒下":"冒險失敗",32,win?mint:rose,true);
        text(400,310,win?"六層迷宮全數突破！":"第 "+to_string(game.level())+(game.expired()?" 層時間用盡":" 層生命歸零")+"，重試將回到本層起點",20,gold,true);
        if (win) {
            button(200,382,190,44,"R   重新開始",K::R,gold);
            button(410,382,190,44,"Esc   主選單",K::Escape,gray);
        } else {
            button(157,382,148,44,"R   重試本關",K::R,gold);
            button(315,382,175,44,"N   從第一關開始",K::N,mint);
            button(500,382,142,44,"Esc   主選單",K::Escape,gray);
        }
    }
}
