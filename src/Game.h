#pragma once
#include "Entity.h"
#include "Map.h"
#include "Battle.h"
#include <memory>
#include <map>
class Game {
    Player hero;
    Map maze;
    std::map<int,std::unique_ptr<Monster>> foes;
    int target = -1;
    Battle battle;
    std::map<int,Item> loot;
public:
    Game();
    const auto& items() const { return loot; }
    void drink() { hero.drink(); }
    static int index(Point p) { return p.y*Map::width+p.x; }
    const auto& monsters() const { return foes; }
    const Monster* enemy() const { return target<0 ? nullptr : foes.at(target).get(); }
    bool danger() const { return enemy() && enemy()->charged(battle.turn()); }
    void fight(bool guard);
    const Map& map() const { return maze; }
    const Player& player() const { return hero; }
    void move(Point direction);
};
