#include "Game.h"
#include "Entity.h"
#include <cassert>
#include <queue>
#include <iostream>
#include <fstream>
#include <algorithm>

// Find a shortest path using only open tiles. Never modify game state directly.
std::string route(const Game& game, int goal) {
    std::map<int,std::string> paths;
    std::queue<Point> q;
    q.push(game.player().pos());
    paths[Game::index(q.front())]="";
    while (!q.empty()) {
        Point p=q.front();
        q.pop();
        int id=Game::index(p);
        if (id==goal) return paths.at(id);
        for (auto [key,d] : std::map<char,Point>{{'A',{-1,0}},{'D',{1,0}},{'W',{0,-1}},{'S',{0,1}}}) {
            Point next=p+d;
            int n=Game::index(next);
            if (!game.map().open(next) || paths.count(n)) continue;
            paths[n]=paths.at(id)+key;
            q.push(next);
        }
    }
    assert(false && "unreachable room");
    return "";
}

void runCampaign(bool careful) {
    Game game;
    std::ofstream log(careful?"build/win.txt":"build/loss.txt");
    Player entry=game.player();
    int fights=0;
    for (int action=0; action<3000 && !game.won() && game.player().alive(); ++action) {
        if (game.enemy()) {
            if (careful && game.player().hp()<=55 && game.player().inventory().potions()) {
                game.drink();
                log << 'H';
            }
            bool guard=careful && game.danger();
            log << (guard?'G':'X');
            game.fight(guard);
            if (!game.enemy()) ++fights;
            continue;
        }
        int goal=Game::index(Game::gate);
        if (!game.items().empty()) {
            goal=game.items().begin()->first;
            for (auto [id,item] : game.items()) if (item==Item::Chest) goal=id;
        } else if (!game.monsters().empty()) goal=game.monsters().begin()->first;
        auto path=route(game,goal);
        assert(!path.empty());
        char key=path.front();
        log << key;
        int level=game.level();
        game.move({(key=='D')-(key=='A'),(key=='S')-(key=='W')});
        if (level!=game.level()) {
            constexpr int limits[]={120,135,150,165,180,210};
            assert(game.secondsLeft()==limits[game.level()-1]);
            entry=game.player();
            assert(game.level()==level+1 && game.player().defense()==3+level);
            std::cout << "Floor " << level << " cleared, HP " << game.player().hp() << std::endl;
        }
    }
    std::cout << "Floor " << game.level() << " HP " << game.player().hp()
              << " fights " << fights << " sword " << game.player().inventory().weapon() << std::endl;
    if (careful) {
        assert(game.won() && game.level()==6 && fights==22);
        assert(game.player().inventory().weapon()==6);
    } else {
        assert(!game.player().alive() && !game.won());
        int floor=game.level();
        game.retryFloor();
        auto& p=game.player();
        assert(game.level()==floor && !game.enemy() && p.pos()==entry.pos());
        assert(p.hp()==entry.hp() && p.attack()==entry.attack() && p.defense()==entry.defense());
        assert(p.inventory().potions()==entry.inventory().potions());
        assert(p.inventory().weapon()==entry.inventory().weapon());
        assert(game.items().size()==2 && int(game.monsters().size())==2+floor/2);
        for (auto& foe : game.monsters()) assert(foe.second->hp()==foe.second->maxHp());
        std::cout << "Retry floor " << floor << " HP " << p.hp() << " sword " << p.inventory().weapon() << std::endl;
    }
}
int main() {
    Game timed;
    timed.elapse(119999999);
    assert(!timed.lost() && timed.secondsLeft()==1);
    timed.elapse(1);
    assert(timed.expired() && timed.lost() && timed.player().alive());
    timed.move({0,1});
    assert((timed.player().pos()==Point{1,1}));
    timed.retryFloor();
    assert(!timed.lost() && timed.secondsLeft()==120);
    runCampaign(true);
    runCampaign(false);
    Player hero;
    Monster slime(12,5,1);
    Entity& enemy = slime;
    enemy.damage(50);
    assert(!enemy.alive() && enemy.hp() == 0);
    hero.damage(5);
    hero.heal(20);
    assert(hero.hp() == 100);
    Game game;
    game.move({-1,0});
    assert(game.player().pos().x == 1);
    Point dir = game.map().open({2,1}) ? Point{1,0} : Point{0,1};
    game.move(dir);
    assert((game.player().pos() == Point{1,1}+dir));
    assert(!game.map().open({2,2}) && !game.map().open({-1,5}));
    Battle battle;
    Monster tank(60,9,2);
    battle.play(hero,tank,false);
    battle.play(hero,tank,false);
    assert(tank.charged(battle.turn()) && hero.hp()==88);
    battle.play(hero,tank,true);
    assert(tank.hp()==20 && hero.hp()==88);
    battle.play(hero,slime,false);
    assert(hero.hp()==88);
    hero.pickup(Item::Chest);
    assert(hero.attack()==15 && hero.inventory().weapon()==1);
    assert(hero.drink() && hero.hp()==100);
    assert(!hero.drink() && hero.inventory().potions()==2);
    hero.damage(99);
    assert(hero.drink() && hero.drink() && !hero.drink());
    Boss king;
    Monster& polymorphic = king;
    assert(polymorphic.charged(2) && !polymorphic.charged(3));
    assert(game.level()==1 && game.monsters().size()==2);
    for (int i=1;i<=6;i++) {
        Map maze(i);
        assert(maze.open(Game::gate));
        Point p{1,1};
        assert(maze.path(p,{0,0}).empty() && maze.path(p,p).empty());
        for (Point next : maze.path(p,Game::gate)) {
            assert(maze.open(next) && std::abs(next.x-p.x)+std::abs(next.y-p.y)==1);
            p=next;
        }
        assert(p==Game::gate);
        for (int y=1;y<14;y+=2)
            for (int x=1;x<18;x+=2) assert(maze.open({x,y}));
    }
}
