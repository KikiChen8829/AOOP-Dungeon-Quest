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
}
