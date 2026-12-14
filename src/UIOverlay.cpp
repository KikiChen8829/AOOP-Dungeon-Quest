#include "UI.h"
#include "UIColors.h"
using namespace UIColors;
using K = sf::Keyboard;
using std::to_string;

void UI::drawOverlay() {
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
