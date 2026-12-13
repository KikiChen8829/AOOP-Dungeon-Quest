#include "Game.h"
void Game::move(Point direction) {
    Point p = hero.pos() + direction;
    if (p.x >= 1 && p.x <= 17 && p.y >= 1 && p.y <= 13)
        hero.moveTo(p);
}
