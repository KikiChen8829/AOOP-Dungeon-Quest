#pragma once
#include "Entity.h"
class Game {
    Player hero;
public:
    const Player& player() const { return hero; }
    void move(Point direction);
};
