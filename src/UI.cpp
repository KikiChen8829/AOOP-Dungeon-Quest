#include "UI.h"
using K = sf::Keyboard;
using std::to_string;
constexpr unsigned gold=0xffcf73, mint=0x68efca, rose=0xff767d, gray=0xaaa7c5;

UI::UI(sf::RenderTarget& target) : out(target) {
    if (!font.loadFromFile("C:/Windows/Fonts/msjhbd.ttc"))
        font.loadFromFile("C:/Windows/Fonts/msyh.ttc");
}
bool UI::key(K::Key k) {
    if (screen==Screen::Title) {
        if (k==K::Escape) return false;
        if (k==K::F1) screen=Screen::Help;
        if (k==K::Enter) { game=Game{}; screen=Screen::Play; }
    } else if (screen==Screen::Help) {
        if (k==K::Escape || k==K::Enter) screen=Screen::Title;
    } else if (screen==Screen::Bag) {
        if (k==K::H) game.drink();
        if (k==K::Escape || k==K::I) screen=Screen::Play;
    } else if (screen==Screen::Pause) {
        if (k==K::Escape) screen=Screen::Play;
        if (k==K::M) screen=Screen::Title;
    } else if (screen==Screen::Win || screen==Screen::Loss) {
        if (k==K::R) { game=Game{}; screen=Screen::Play; }
        if (k==K::Escape) screen=Screen::Title;
    } else {
        switch (k) {
            case K::W: case K::Up: game.move({0,-1}); break;
            case K::S: case K::Down: game.move({0,1}); break;
            case K::A: case K::Left: game.move({-1,0}); break;
            case K::D: case K::Right: game.move({1,0}); break;
            case K::Space: game.fight(false); break;
            case K::G: game.fight(true); break;
            case K::H: game.drink(); break;
            case K::I: screen=Screen::Bag; break;
            case K::Escape: screen=Screen::Pause; break;
            default: break;
        }
        if (!game.player().alive()) screen=Screen::Loss;
        if (game.won()) screen=Screen::Win;
    }
    return true;
}
void UI::box(int x,int y,int w,int h,unsigned rgb) {
    sf::RectangleShape rect({float(w),float(h)});
    rect.setPosition(x,y);
    rect.setFillColor(sf::Color((rgb<<8)|255));
    out.draw(rect);
}
void UI::text(int x,int y,std::string s,int size,unsigned rgb,bool center) {
    sf::Text line(sf::String::fromUtf8(s.begin(),s.end()),font,size);
    line.setFillColor(sf::Color((rgb<<8)|255));
    if (center) x -= int(line.getLocalBounds().width/2);
    line.setPosition(x,y);
    out.draw(line);
}
void UI::world() {
    for (int y=0;y<Map::height;++y)
        for (int x=0;x<Map::width;++x)
            if (!game.map().open({x,y})) box(20+x*40,20+y*40,39,39,0x454160);
    auto token=[&](Point p,unsigned color) { box(27+p.x*40,27+p.y*40,26,26,color); };
    token(Game::gate,mint);
    for (auto& pair : game.monsters()) token({pair.first%19,pair.first/19},rose);
    for (auto [id,item] : game.items()) token({id%19,id/19},item==Item::Chest?gold:mint);
    token(game.player().pos(),0xffffff);
}
void UI::panel() {
    const auto& p=game.player();
    box(800,20,220,600,0x211f36);
    text(818,38,"FLOOR  0"+to_string(game.level())+"  /  06",22,gold);
    text(818,86,"HP   "+to_string(p.hp())+" / 100",18);
    box(818,118,184,10,0x43324b);
    box(818,118,184*p.hp()/100,10,rose);
    text(818,146,"攻擊 "+to_string(p.attack())+"     防禦 "+to_string(p.defense()));
    text(818,184,"藥水 × "+to_string(p.inventory().potions()),18,mint);
    text(818,222,"敵人 × "+to_string(game.monsters().size()));
    box(818,267,184,2,0x494361);
    if (auto e=game.enemy()) {
        text(818,290,e->name(),22,rose);
        text(818,330,"HP   "+to_string(e->hp())+" / "+to_string(e->maxHp()));
        text(818,375,game.danger()?"重擊！按 G 反擊":"普通攻擊",18,gold);
        text(818,433,"Space   揮劍");
        text(818,470,"G           格擋");
    } else {
        text(818,292,game.message(),16,gold);
        text(818,433,"WASD   移動");
        text(818,470,"碰觸敵人進入戰鬥",16,gray);
    }
    text(818,510,"H    喝藥    I    背包");
    text(818,560,"Esc   暫停",16,gray);
}
void UI::draw() {
    box(0,0,1040,640,0x110f20);
    if (screen==Screen::Title) {
        text(520,145,"DUNGEON QUEST",58,gold,true);
        text(520,235,"失 落 迷 宮",30,mint,true);
        text(520,400,"Enter    開始冒險",24,gold,true);
        text(520,460,"F1    操作說明       Esc    離開",18,gray,true);
        return;
    }
    if (screen==Screen::Help) {
        text(520,85,"冒險指南",32,gold,true);
        text(190,175,"WASD 或方向鍵一步一格。找寶箱升級武器，拾取紅色藥水。");
        text(190,230,"碰到敵人進入回合戰。按空白鍵攻擊，敵人蓄力時按 G 反擊。");
        text(190,285,"H 補 45 點生命，不消耗回合。I 查看背包。Esc 暫停。");
        text(190,340,"擊敗所有守衛，走到右下角出口。換層恢復 25 點生命並提升防禦。");
        text(190,395,"第六層清怪後，在出口擊敗虛空之王。");
        text(520,515,"Enter    返回主選單",20,mint,true);
        return;
    }
    world();
    panel();
    if (screen==Screen::Play) return;
    box(135,180,530,280,gold);
    box(138,183,524,274,0x171527);
    if (screen==Screen::Bag) {
        auto& bag=game.player().inventory();
        text(400,210,"冒險背包",28,gold,true);
        text(400,275,"長劍  +"+to_string(bag.weapon())+"     攻擊加成 "+to_string(bag.weapon()*3),20,mint,true);
        text(400,330,"H   回血藥水 × "+to_string(bag.potions())+"    ( +45 HP )",20,rose,true);
        text(400,400,"I   關閉",18,gray,true);
    } else if (screen==Screen::Pause) {
        text(400,250,"暫停冒險",30,gold,true);
        text(400,345,"Esc   繼續       M   放棄本局並返回選單",18,gray,true);
    } else {
        bool win=screen==Screen::Win;
        text(400,245,win?"虛空之王已倒下":"冒險失敗",32,win?mint:rose,true);
        text(400,310,win?"六層迷宮全數突破！":"止步於第 "+to_string(game.level())+" 層",20,gold,true);
        text(400,395,"R   重新開始       Esc   主選單",18,gray,true);
    }
}
