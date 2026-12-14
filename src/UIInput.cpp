#include "UI.h"
#include "Sound.h"
using K = sf::Keyboard;

bool UI::key(K::Key k) {
    walk.clear();
    buttons.clear();
    if (k==K::F2) { sound=!sound; enableAudio(sound); return true; }
    int hp=game.player().hp(), level=game.level();
    auto items=game.items().size();
    int fish=game.fishId();
    bool swing=game.enemy() && screen==Screen::Play && (k==K::Space || k==K::G || (k==K::F && game.ready()));
    bool heavy=swing && game.danger();
    int previousHP=swing?game.enemy()->hp():0;
    if (swing) {
        impact.origin=game.player().pos();
        impact.target=game.targetId();
        impact.guard=k==K::G;
        impact.claw=k==K::F;
    }
    if (screen==Screen::Title) {
        if (k==K::Escape) return false;
        if (k==K::F1) screen=Screen::Help;
        if (k==K::Enter) { game=Game{}; screen=Screen::Play; }
    } else if (screen==Screen::Help) {
        if (k==K::Escape || k==K::Enter) screen=Screen::Title;
    } else if (screen==Screen::Bag) {
        if (k==K::H) game.drink();
        if (k==K::Escape || k==K::I) screen=Screen::Play;
    } else if (screen==Screen::Pause) {
        if (k==K::Escape) screen=Screen::Play;
        if (k==K::M) screen=Screen::Title;
    } else if (screen==Screen::Win || screen==Screen::Loss) {
        if (k==K::R && screen==Screen::Loss) {
            game.retryFloor();
            screen=Screen::Play;
        } else if (k==K::R || k==K::N) {
            game=Game{};
            screen=Screen::Play;
        }
        if (k==K::Escape) screen=Screen::Title;
    } else {
        switch (k) {
            case K::W: case K::Up: game.move({0,-1}); break;
            case K::S: case K::Down: game.move({0,1}); break;
            case K::A: case K::Left: game.move({-1,0}); break;
            case K::D: case K::Right: game.move({1,0}); break;
            case K::Space: game.fight(false); break;
            case K::F: game.fight(false,true); break;
            case K::G: game.fight(true); break;
            case K::H: game.drink(); break;
            case K::I: screen=Screen::Bag; break;
            case K::Escape: screen=Screen::Pause; break;
            default: break;
        }
        if (game.lost()) screen=Screen::Loss;
        if (game.won()) screen=Screen::Win;
    }
    if (screen!=Screen::Play) impact.target=-1;
    if (swing) {
        impact.dealt=previousHP-(game.enemy()?game.enemy()->hp():0);
        impact.taken=hp-game.player().hp();
        impact.timer.restart();
    } else if (screen!=Screen::Play || level!=game.level()) impact.target=-1;
    if (sound) {
        if (screen==Screen::Loss) playCue(Cue::Defeat);
        else if (game.won() || level!=game.level() || items!=game.items().size() || fish!=game.fishId()) playCue(Cue::Treasure);
        else if (swing) {
            playCue(impact.guard?Cue::Block:Cue::Strike);
            if (impact.claw) playCue(Cue::Chime);
            if (impact.taken) playCue(heavy?Cue::Heavy:Cue::Hurt);
            if (!game.enemy()) playCue(Cue::Finish);
        } else if (game.player().hp()>hp) playCue(Cue::Chime);
    }
    return true;
}
