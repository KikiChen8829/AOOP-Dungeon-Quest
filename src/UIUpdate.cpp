#include "UI.h"
#include "Sound.h"

void UI::tick(sf::Time elapsed) {
    if (screen!=Screen::Play) return;
    game.elapse(elapsed.asMicroseconds());
    if (game.expired()) {
        screen=Screen::Loss;
        buttons.clear();
        walk.clear();
        impact.target=-1;
        if (sound) playCue(Cue::Defeat);
    }
}
void UI::update() {
    if (walk.empty() || step.getElapsedTime().asMilliseconds()<105) return;
    step.restart();
    auto from=game.player().pos(), next=walk.front();
    walk.pop_front();
    auto level=game.level();
    auto items=game.items().size();
    int fish=game.fishId();
    game.move({next.x-from.x,next.y-from.y});
    if (game.enemy() || game.level()!=level) walk.clear();
    if (level!=game.level()) impact.target=-1;
    if (sound && (game.level()!=level || items!=game.items().size() || fish!=game.fishId())) playCue(Cue::Treasure);
}
