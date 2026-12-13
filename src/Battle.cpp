#include "Battle.h"
#include <algorithm>
void Battle::play(Player& player, Monster& foe, bool guard) {
    if (!player.alive() || !foe.alive()) return;
    bool heavy = foe.charged(round++);
    int hit = std::max(1, player.attack()-foe.defense());
    int incoming = std::max(1, foe.attack()-player.defense());
    if (guard && heavy) {
        foe.damage(2*hit);
        return;
    }
    if (!guard) foe.damage(hit);
    if (foe.alive())
        player.damage(guard ? 2 : incoming*(heavy?2:1));
}
