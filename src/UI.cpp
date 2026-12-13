#include "Sound.h"
#include "Art.h"
#include "UI.h"
using K = sf::Keyboard;
using std::to_string;
constexpr unsigned gold=0xffcf73, mint=0x68efca, rose=0xff767d, gray=0xaaa7c5;

UI::UI(sf::RenderTarget& target,bool audio) : out(target), sound(audio) {
    if (sound) enableAudio(true);
    if (!font.loadFromFile("C:/Windows/Fonts/msjhbd.ttc") && !font.loadFromFile("C:/Windows/Fonts/msjh.ttc"))
        font.loadFromFile("C:/Windows/Fonts/msyh.ttc");
}
void UI::button(int x,int y,int w,int h,std::string label,K::Key action,unsigned color) {
    sf::IntRect area(x,y,w,h);
    buttons.push_back({area,action});
    bool over=area.contains(cursor);
    box(x,y,w,h,over?0xfff6db:color);
    box(x+2,y+2,w-4,h-4,over?0x484063:0x28243f);
    text(x+w/2,y+h/2-12,label,h>48?21:16,over?0xffffff:color,true);
}
bool UI::click(int x,int y) {
    walk.clear();
    for (auto b : buttons)
        if (b.area.contains(x,y)) return key(b.action);
    if (screen!=Screen::Play || !sf::IntRect(20,20,760,600).contains(x,y)) return true;
    Point destination{(x-20)/40,(y-20)/40};
    if (game.enemy()) {
        if (Game::index(destination)==game.targetId()) return key(K::Space);
    } else {
        walk=game.map().path(game.player().pos(),destination);
        step.restart();
    }
    return true;
}
void UI::tick(sf::Time elapsed) {
    if (screen!=Screen::Play) return;
    game.elapse(elapsed.asMicroseconds());
    if (game.expired()) {
        screen=Screen::Loss;
        buttons.clear();
        walk.clear();
        impact.target=-1;
        if (sound) playCue(Cue::Defeat);
    }
}
void UI::update() {
    if (walk.empty() || step.getElapsedTime().asMilliseconds()<105) return;
    step.restart();
    auto from=game.player().pos(), next=walk.front();
    walk.pop_front();
    auto level=game.level();
    auto items=game.items().size();
    game.move({next.x-from.x,next.y-from.y});
    if (game.enemy() || game.level()!=level) walk.clear();
    if (level!=game.level()) impact.target=-1;
    if (sound && (game.level()!=level || items!=game.items().size())) playCue(Cue::Treasure);
}
bool UI::key(K::Key k) {
    walk.clear();
    buttons.clear();
    if (k==K::F2) { sound=!sound; enableAudio(sound); return true; }
    int hp=game.player().hp(), level=game.level();
    auto items=game.items().size();
    bool swing=game.enemy() && screen==Screen::Play && (k==K::Space || k==K::G);
    bool heavy=swing && game.danger();
    int previousHP=swing?game.enemy()->hp():0;
    if (swing) {
        impact.origin=game.player().pos();
        impact.target=game.targetId();
        impact.guard=k==K::G;
    }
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
        if (k==K::R && screen==Screen::Loss) {
            game.retryFloor();
            screen=Screen::Play;
        } else if (k==K::R || k==K::N) {
            game=Game{};
            screen=Screen::Play;
        }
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
        if (game.lost()) screen=Screen::Loss;
        if (game.won()) screen=Screen::Win;
    }
    if (screen!=Screen::Play) impact.target=-1;
    if (swing) {
        impact.dealt=previousHP-(game.enemy()?game.enemy()->hp():0);
        impact.taken=hp-game.player().hp();
        impact.timer.restart();
    } else if (screen!=Screen::Play || level!=game.level()) impact.target=-1;
    if (sound) {
        if (screen==Screen::Loss) playCue(Cue::Defeat);
        else if (game.won() || level!=game.level() || items!=game.items().size()) playCue(Cue::Treasure);
        else if (swing) {
            playCue(impact.guard?Cue::Block:Cue::Strike);
            if (impact.taken) playCue(heavy?Cue::Heavy:Cue::Hurt);
            if (!game.enemy()) playCue(Cue::Finish);
        } else if (game.player().hp()>hp) playCue(Cue::Chime);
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
    button(374,453,292,54,"Enter    開始冒險",K::Enter,gold);
    button(303,538,158,42,"F1   操作說明",K::F1,mint);
    button(473,538,126,42,sound?"F2   靜音":"F2   開聲",K::F2,gray);
    button(611,538,126,42,"Esc   離開",K::Escape,gray);
}
void UI::drawStrike() {
    float t=impact.timer.getElapsedTime().asSeconds();
    if (impact.target<0 || t>=0.65f) return;
    int x=40+40*(impact.target%Map::width), y=40+40*(impact.target/Map::width);
    int px=40+40*impact.origin.x, py=40+40*impact.origin.y;
    unsigned tint=impact.guard?mint:gold;
    if (t<0.30f) {
        int sweep=int(16*t/0.30f);
        if (impact.dealt>0) {
            for (int i=0;i<8;++i) {
                int n=sweep-i;
                if (n<0 || n>12) continue;
                box(x-20+3*n,y+16-3*n,7,7,tint);
                box(x-19+3*n,y+17-3*n,4,4,0xffffff);
            }
            for (int d : {-1,1}) {
                box(x+d*(sweep+6),y+sweep,4,4,tint);
                box(x+d*sweep,y-6-sweep,4,4,0xfff6db);
            }
        }
        if (impact.guard) {
            for (int i=-4;i<=4;++i)
                box(px+4*i,py+19-2*std::abs(i),4,4,mint);
        }
    }
    auto number=[&](int cx,int cy,int amount,unsigned color) {
        if (!amount) return;
        std::string label="-"+to_string(amount);
        int top=cy-25-int(t*29);
        text(cx+1,top+2,label,18,0x110f20,true);
        text(cx,top,label,18,color,true);
    };
    number(x,y,impact.dealt,tint);
    number(px,py,impact.taken,rose);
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
    for (Point p : walk) box(37+p.x*40,37+p.y*40,6,6,mint);
    sprite(Art::gate,702,542);
    for (auto [id,item] : game.items())
        sprite(item==Item::Chest?Art::chest:Art::bottle,22+id%19*40,22+id/19*40);
    for (auto& pair : game.monsters()) {
        int id=pair.first,x=22+id%19*40,y=22+id/19*40;
        if (pair.second.get()==game.enemy()) box(x,y+35,36,4,rose);
        auto foe=pair.second.get();
        auto pixels=dynamic_cast<Boss*>(foe)?Art::king:
                    dynamic_cast<Sentinel*>(foe)?Art::sentinel:
                    dynamic_cast<Bat*>(foe)?Art::bat:Art::slime;
        sprite(pixels,x,y-bob);
    }
    Point p=game.player().pos();
    box(22+p.x*40,57+p.y*40,36,3,mint);
    int dx=0,dy=0;
    float t=impact.timer.getElapsedTime().asSeconds();
    if (impact.target>=0 && p==impact.origin && t<0.24f && impact.dealt>0) {
        int reach=int(10*(1-std::abs(t/0.12f-1)));
        dx=reach*(impact.target%Map::width-p.x);
        dy=reach*(impact.target/Map::width-p.y);
    }
    sprite(Art::knight,22+p.x*40+dx,21+p.y*40+dy);
    drawStrike();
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
    text(818,222,"敵人 × "+to_string(game.monsters().size()),16);
    int left=game.secondsLeft();
    std::string time=to_string(left/60)+(left%60<10?":0":":")+to_string(left%60);
    text(900,219,"剩 "+time,19,left<=10?rose:gold);
    box(818,267,184,2,0x494361);
    if (auto e=game.enemy()) {
        text(818,290,e->name(),22,rose);
        text(818,330,"HP   "+to_string(e->hp())+" / "+to_string(e->maxHp()));
        box(818,363,184,6,0x43324b);
        box(818,363,184*e->hp()/e->maxHp(),6,rose);
        text(818,375,game.danger()?"重擊！按 G 格擋":"普通攻擊",18,gold);
        button(814,414,192,39,"Space    揮劍",K::Space,gold);
        button(814,460,192,39,game.danger()?"G    完全格擋":"G    格擋",K::G,mint);
    } else {
        text(818,292,game.message(),16,gold);
        sprite(Art::chest,818,350);
        sprite(Art::bottle,880,350);
        sprite(Art::gate,944,350);
        text(818,433,"點地面或 WASD 移動",16);
        text(818,470,"碰觸敵人進入戰鬥",16,gray);
    }
    button(814,510,92,40,"H  喝藥",K::H,rose);
    button(914,510,92,40,"I  背包",K::I,mint);
    button(814,562,92,40,"Esc 暫停",K::Escape,gray);
    button(914,562,92,40,sound?"F2 靜音":"F2 開聲",K::F2,gray);
}
void UI::draw() {
    buttons.clear();
    box(0,0,1040,640,0x110f20);
    if (screen==Screen::Title) {
        title();
        return;
    }
    if (screen==Screen::Help) {
        text(520,60,"冒險指南",32,gold,true);
        text(190,125,"HP 或倒數歸零即戰敗。R 重試本關，N 從第一層重新開始。",17,rose);
        text(190,175,"WASD 或方向鍵一步一格。找寶箱升級武器，拾取紅色藥水。");
        text(190,230,"碰到敵人進入回合戰。按空白鍵攻擊，敵人蓄力時按 G 格擋。");
        text(190,285,"H 補 45 點生命，不消耗回合。I 查看背包。Esc 暫停。");
        text(190,340,"擊敗所有守衛，走到右下角出口。換層恢復 25 點生命並提升防禦。");
        text(190,395,"第六層清怪後，在出口擊敗虛空之王。");
        text(190,450,"滑鼠左鍵點地面自動行走，遇敵停下。點怪物揮劍，或點右側按鈕。",17,mint);
        button(390,520,260,44,"Enter    返回主選單",K::Enter,gold);
        return;
    }
    world();
    panel();
    if (screen==Screen::Play) return;
    buttons.clear(); // A modal blocks all controls behind it.
    box(135,180,530,280,gold);
    box(138,183,524,274,0x171527);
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
