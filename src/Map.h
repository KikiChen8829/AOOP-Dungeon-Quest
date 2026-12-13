#pragma once
#include "Entity.h"
class Map {
public:
    static constexpr int width=19, height=15;
    explicit Map(int level=1);
    bool open(Point p) const;
private:
    bool floor[height][width]{};
};
