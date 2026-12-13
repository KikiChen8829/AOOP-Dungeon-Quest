#include "Game.h"
void Game::move(Point direction) {
    Point p = hero.pos() + direction;
    if (maze.open(p))
        hero.moveTo(p);
}
