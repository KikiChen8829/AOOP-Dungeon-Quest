#include "Battle.h"
#include <algorithm>
void Battle::play(Player& player, Monster& foe, bool guard) {
    if (!player.alive() || !foe.alive()) return;
    bool heavy = foe.charged(round++);
    if (guard) {
        if (!heavy) player.damage(2);
        return;
    }
    foe.damage(std::max(1, player.attack()-foe.defense()));
    if (foe.alive()) {
        int incoming=std::max(1, foe.attack()-player.defense());
        player.damage(incoming*(heavy?2:1));
    }
}
