#include "Sound.h"
#include "Art.h"
#include "UI.h"
using K = sf::Keyboard;
using std::to_string;
constexpr unsigned gold=0xffcf73, mint=0x68efca, rose=0xff767d, gray=0xaaa7c5;

UI::UI(sf::RenderTarget& target,bool audio) : out(target), sound(audio) {
    if (!font.loadFromFile("C:/Windows/Fonts/msjhbd.ttc") && !font.loadFromFile("C:/Windows/Fonts/msjh.ttc"))
        font.loadFromFile("C:/Windows/Fonts/msyh.ttc");
}
bool UI::key(K::Key k) {
    if (k==K::F2) { sound=!sound; return true; }
    int hp=game.player().hp(), level=game.level();
    auto items=game.items().size();
    bool swing=game.enemy() && screen==Screen::Play && (k==K::Space || k==K::G);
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
    if (sound) {
        if (screen==Screen::Loss) playCue(Cue::Defeat);
        else if (game.won() || level!=game.level() || items!=game.items().size()) playCue(Cue::Treasure);
        else if (game.player().hp()>hp || (swing && k==K::G)) playCue(Cue::Chime);
        else if (swing) playCue(Cue::Strike);
    }
    return true;
}
void UI::box(int x,int y,int w,int h,unsigned rgb) {
    sf::Color color((rgb<<8)|255);
    for (sf::Vector2i p : {sf::Vector2i{x,y},{x+w,y},{x+w,y+h},{x,y+h}})
        quads.append(sf::Vertex(sf::Vector2f(p),color));
}
void UI::flush() {
    if (quads.getVertexCount()) out.draw(quads);
    quads.clear();
}
void UI::text(int x,int y,std::string s,int size,unsigned rgb,bool center) {
    flush();
    sf::Text line(sf::String::fromUtf8(s.begin(),s.end()),font,size);
    line.setFillColor(sf::Color((rgb<<8)|255));
    if (center) x -= int(line.getLocalBounds().width/2);
    line.setPosition(x,y);
    out.draw(line);
}
void UI::sprite(const char* const* rows,int x,int y,int scale) {
    const std::string keys="owbgrRGtmvV";
    const unsigned colors[]={0x0c0b19,0xfff6db,0x93a6c8,gold,0xff534d,0x942845,
                             0xaa592d,0x743832,mint,0xd485ff,0x7745ac};
    for (int j=0;j<12;j++)
        for (int i=0;i<12;i++) {
            auto k=keys.find(rows[j][i]);
            if (k==std::string::npos) continue;
            unsigned color=colors[k];
            if (rows==Art::gate && !game.monsters().empty() && color==mint) color=0x854b66;
            box(x+i*scale,y+j*scale,scale,scale,color);
        }
}

void UI::title() {
    // Moonlit battlements behind the entrance.
    for (int i=0;i<10;i++) box(0,i*42,1040,42,0x141129+i*0x030306);
    for (int i=1;i<96;i++)
        box(i*127%1040,i*i*13%350,3,3,i%3?0x716789:gold);
    for (int side : {0,1}) {
        for (int i=0;i<7;i++) {
            int x=side?960-i*74:i*74;
            int y=175+(i*43)%70+i*32;
            box(x,y,80,340,0x121021);
            for (int j=0;j<3;j++) box(x+j*30,y-15,19,16,0x121021);
            box(x+32,y+30,10,26,0x694357);
        }
    }
    box(0,408,1040,232,0x100e1e);
    for (int i=0;i<5;++i) {
        box(334-i*40,408+i*42,372+i*80,4,0x332942);
        for (int x : {110,852}) {
            box(x,354+i*43,78,40,0x332e49);
            box(x,354+i*43,78,6,0x5b5271);
        }
    }
    int t=int(clock.getElapsedTime().asSeconds()*3)%2;
    for (int x : {113,855}) sprite(Art::torch,x,282+t*3,6);
    sprite(Art::knight,472,295-t*3,8);
    sprite(Art::slime,230,342+t*3,5);
    sprite(Art::king,741,330-t*3,6);
    text(520,87,"DUNGEON QUEST",62,0x100c1f,true);
    text(520,81,"DUNGEON QUEST",62,gold,true);
    text(520,177,"失  落  迷  宮",32,mint,true);
    box(374,453,292,54,gold);
    box(378,457,284,46,0x392538);
    text(520,463,"Enter    開始冒險",22,gold,true);
    text(520,545,sound?"F1   操作說明     F2   靜音     Esc   離開":"F1   操作說明     F2   開聲     Esc   離開",18,gray,true);
}
void UI::world() {
    const unsigned stone[]={0x474767,0x39576a,0x405e58,0x624455,0x51416d,0x713e49};
    unsigned base=stone[game.level()-1];
    int bob=int(clock.getElapsedTime().asSeconds()*3)%2*3;
    for (int j=0;j<Map::height;++j) {
        for (int i=0;i<Map::width;++i) {
            int x=20+i*40, y=20+j*40, seed=(i*17+j*11+i*j)%9;
            if (!game.map().open({i,j})) {
                box(x,y,39,37,base);
                box(x,y,39,4,base+0x262639);
                box(x,y+17,39,3,0x201c34);
                box(x+24,y,3,18,0x201c34);
                box(x+8,y+20,3,17,0x201c34);
                box(x,y+32,39,5,base-0x14141a);
                if (seed<3) box(x+13,y+6,6,3,base+0x11111b);
                if ((i==0 || i==18) && j==7) sprite(Art::torch,x+2,y-bob);
            } else {
                box(x,y,39,39,seed%2?0x211e32:0x252236);
                box(x+6+seed*2,y+24,6,3,0x332e45);
                if (!game.map().open({i,j-1})) box(x,y,40,6,0x171427);
            }
        }
    }
    sprite(Art::gate,702,542);
    for (auto [id,item] : game.items())
        sprite(item==Item::Chest?Art::chest:Art::bottle,22+id%19*40,22+id/19*40);
    for (auto& pair : game.monsters()) {
        int id=pair.first,x=22+id%19*40,y=22+id/19*40;
        if (pair.second.get()==game.enemy()) box(x,y+35,36,4,rose);
        sprite(id==Game::index(Game::gate)?Art::king:Art::slime,x,y-bob);
    }
    Point p=game.player().pos();
    box(22+p.x*40,57+p.y*40,36,3,mint);
    sprite(Art::knight,22+p.x*40,21+p.y*40);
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
        box(818,363,184,6,0x43324b);
        box(818,363,184*e->hp()/e->maxHp(),6,rose);
        text(818,375,game.danger()?"重擊！按 G 反擊":"普通攻擊",18,gold);
        text(818,433,"Space   揮劍");
        text(818,470,"G           格擋");
    } else {
        text(818,292,game.message(),16,gold);
        sprite(Art::chest,818,350);
        sprite(Art::bottle,880,350);
        sprite(Art::gate,944,350);
        text(818,433,"WASD   移動");
        text(818,470,"碰觸敵人進入戰鬥",16,gray);
    }
    text(818,510,"H    喝藥    I    背包");
    text(818,560,sound?"Esc 暫停    F2 靜音":"Esc 暫停    F2 開聲",16,gray);
}
void UI::draw() {
    box(0,0,1040,640,0x110f20);
    if (screen==Screen::Title) {
        title();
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
