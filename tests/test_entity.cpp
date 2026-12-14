#include "Entity.h"
#include <cassert>
#include <iostream>

void testHealthBoundaries() {
    Player player;

    assert(player.hp() == 100);
    assert(player.maxHp() == 100);
    assert(player.alive());

    // Negative damage must not change health.
    player.damage(-10);
    assert(player.hp() == 100);

    player.damage(30);
    assert(player.hp() == 70);

    // Negative healing must not change health.
    player.heal(-10);
    assert(player.hp() == 70);

    // Health must not exceed maximum health.
    player.heal(100);
    assert(player.hp() == 100);

    // Health must not become negative.
    player.damage(200);
    assert(player.hp() == 0);
    assert(!player.alive());
}

void testPlayerAdvance() {
    Player player;

    player.damage(50);
    player.moveTo({5, 5});

    int oldDefense = player.defense();

    player.advance();

    assert(player.hp() == 75);
    assert(player.defense() == oldDefense + 1);
    assert((player.pos() == Point{1, 1}));

    player.advance();
    assert(player.hp() == 100);
    assert(player.defense() == oldDefense + 2);
}

void testMonsterStats() {
    Bat bat(2);
    assert(bat.hp() == 28);
    assert(bat.attack() == 13);
    assert(bat.defense() == 2);

    Sentinel sentinel(3);
    assert(sentinel.hp() == 44);
    assert(sentinel.attack() == 14);
    assert(sentinel.defense() == 5);

    Boss boss;
    assert(boss.hp() == 160);
    assert(boss.attack() == 24);
    assert(boss.defense() == 7);
}

int main() {
    testHealthBoundaries();
    testPlayerAdvance();
    testMonsterStats();

    std::cout << "All entity tests passed!" << std::endl;
    return 0;
}
