#include "UI.h"
#include "Art.h"
#include "UIColors.h"
#include <algorithm>
using K = sf::Keyboard;
using std::to_string;
using namespace UIColors;

void UI::panel() {
    const auto& p=game.player();
    box(800,20,220,600,0x3c2567);
    text(818,38,"FLOOR  0"+to_string(game.level())+"  /  06",22,gold);
    sprite(Art::heart,965,82,3);
    text(818,86,"HP   "+to_string(p.hp())+" / 100",18);
    box(818,118,184,10,0x43324b);
    box(818,118,184*p.hp()/100,10,rose);
    text(818,146,"攻擊 "+to_string(p.attack())+"     防禦 "+to_string(p.defense()));
    text(818,184,"藥水 × "+to_string(p.inventory().potions()),18,mint);
    text(818,222,"敵人 × "+to_string(game.monsters().size()),16);
    int left=game.secondsLeft();
    std::string time=to_string(left/60)+(left%60<10?":0":":")+to_string(left%60);
    text(900,219,"剩 "+time,19,left<=10?rose:gold);
    if (game.ready() && game.enemy()) {
        button(814,250,192,36,"F   貓爪連擊 ×3",K::F,rose);
    } else {
        text(818,255,game.ready()?"貓爪就緒":"揮劍蓄力",16,mint);
        for (int i=0;i<3;++i) box(916+i*30,261,24,10,i<game.charge()?gold:0x805ba9);
    }
    if (auto e=game.enemy()) {
        text(818,290,e->name(),22,rose);
        sprite(Art::star,965,286,3);
        text(818,330,"HP   "+to_string(e->hp())+" / "+to_string(e->maxHp()));
        box(818,363,184,6,0x43324b);
        box(818,363,184*e->hp()/e->maxHp(),6,rose);
        int hit=std::max(1,p.attack()-e->defense());
        std::string hint=game.danger()?"重擊！按 G 格擋":"普通攻擊";
        if (e->hp()<=hit) hint="一劍可擊敗！";
        else if (game.ready() && e->hp()<=3*hit) hint="按 F 可擊敗！";
        text(818,375,hint,17,gold);
        button(814,414,192,39,"Space    揮劍",K::Space,gold);
        button(814,460,192,39,game.danger()?"G    完全格擋":"G    格擋",K::G,mint);
    } else {
        text(818,292,game.message(),16,gold);
        sprite(Art::fish,818,329);
        text(862,337,"小魚乾・自動使用",16,gold);
        text(818,365,"加 5 秒，貓爪能量全滿",16,gray);
        text(818,394,"戰鬥按 F 打出三倍傷害",16,mint);
        text(818,433,"點地面或 WASD 移動",16);
        text(818,470,"碰觸敵人進入戰鬥",16,gray);
    }
    button(814,510,92,40,"H  喝藥",K::H,rose);
    button(914,510,92,40,"I  背包",K::I,mint);
    button(814,562,92,40,"Esc 暫停",K::Escape,gray);
    button(914,562,92,40,sound?"F2 靜音":"F2 開聲",K::F2,gray);
}
