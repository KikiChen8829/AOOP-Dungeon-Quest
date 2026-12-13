#include "Game.h"
Game::Game() {
    loot[index({5,1})] = Item::Chest;
    loot[index({7,7})] = Item::Potion;
    foes[index({3,3})] = std::make_unique<Monster>(30,10,2);
}
void Game::fight(bool guard) {
    if (!enemy() || !hero.alive()) return;
    battle.play(hero, *foes.at(target), guard);
    if (!enemy()->alive()) {
        foes.erase(target);
        target = -1;
    }
}
void Game::move(Point direction) {
    if (enemy() || !hero.alive()) return;
    Point p = hero.pos() + direction;
    if (!maze.open(p)) return;
    if (foes.count(index(p))) {
        target = index(p);
        battle = Battle{};
        return;
    }
    hero.moveTo(p);
    auto it = loot.find(index(p));
    if (it != loot.end()) {
        hero.pickup(it->second);
        loot.erase(it);
    }
}
