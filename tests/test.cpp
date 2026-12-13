#include "Game.h"
#include "Entity.h"
#include <cassert>
int main() {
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
        for (int y=1;y<14;y+=2)
            for (int x=1;x<18;x+=2) assert(maze.open({x,y}));
    }
}
