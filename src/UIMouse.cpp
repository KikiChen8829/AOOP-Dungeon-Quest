#include "UI.h"
using K = sf::Keyboard;

bool UI::click(int x,int y) {
    walk.clear();
    for (auto b : buttons)
        if (b.area.contains(x,y)) return key(b.action);
    if (screen!=Screen::Play || !sf::IntRect(20,20,760,600).contains(x,y)) return true;
    Point destination{(x-20)/40,(y-20)/40};
    if (game.enemy()) {
        if (Game::index(destination)==game.targetId()) return key(K::Space);
    } else {
        walk=game.map().path(game.player().pos(),destination);
        step.restart();
    }
    return true;
}
