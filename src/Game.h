#pragma once
#include "Entity.h"
#include "Map.h"
class Game {
    Player hero;
    Map maze;
public:
    const Map& map() const { return maze; }
    const Player& player() const { return hero; }
    void move(Point direction);
};
