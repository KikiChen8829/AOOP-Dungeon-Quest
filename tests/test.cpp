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
    game.move({1,0});
    assert(game.player().pos().x == 2);
}
