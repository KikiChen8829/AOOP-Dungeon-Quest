#include "Entity.h"
#include "Battle.h"
#include <algorithm>
#include <cassert>
#include <iostream>

void testNormalAttack() {
    Player player;
    Boss foe;
    Battle battle;

    int oldHp = foe.hp();
    int hit = std::max(1, player.attack() - foe.defense());

    battle.play(player, foe, false, false);

    assert(foe.hp() == oldHp - hit);
}

void testClawAttack() {
    Player player;
    Boss foe;
    Battle battle;

    int oldHp = foe.hp();
    int hit = std::max(1, player.attack() - foe.defense());

    battle.play(player, foe, false, true);

    assert(foe.hp() == oldHp - 3 * hit);
}

void testGuard() {
    Player player;
    Boss foe;
    Battle battle;

    int oldHp = player.hp();
    int foeHp = foe.hp();

    battle.play(player, foe, true, false);

    assert(foe.hp() == foeHp);
    assert(player.hp() == oldHp ||
           player.hp() == oldHp - 2);
}

void testDefeatedMonster() {
    Player player;
    Bat foe(1);
    Battle battle;

    foe.damage(10000);
    int oldHp = player.hp();

    battle.play(player, foe, false, false);

    assert(!foe.alive());
    assert(foe.hp() == 0);
    assert(player.hp() == oldHp);
}

void testDefeatedPlayer() {
    Player player;
    Bat foe(1);
    Battle battle;

    player.damage(10000);
    int oldHp = foe.hp();

    battle.play(player, foe, false, false);

    assert(!player.alive());
    assert(player.hp() == 0);
    assert(foe.hp() == oldHp);
}

void testChargedAttackDamage() {
    Player player;
    Boss foe;
    Battle battle;

    int incoming = std::max(1, foe.attack() - player.defense());

    // Round 1: normal enemy attack.
    int oldHp = player.hp();
    battle.play(player, foe, false, false);
    assert(player.hp() == oldHp - incoming);

    // Round 2: charged enemy attack.
    oldHp = player.hp();
    battle.play(player, foe, false, false);
    assert(player.hp() == oldHp - 2 * incoming);
}

void testGuardAgainstChargedAttack() {
    Player player;
    Boss foe;
    Battle battle;

    int oldHp = player.hp();
    int foeHp = foe.hp();

    // Round 1: guarding a normal attack costs 2 HP.
    battle.play(player, foe, true, false);
    assert(player.hp() == oldHp - 2);
    assert(foe.hp() == foeHp);

    // Round 2: guarding a charged attack prevents damage.
    oldHp = player.hp();
    battle.play(player, foe, true, false);
    assert(player.hp() == oldHp);
    assert(foe.hp() == foeHp);
}

void testLethalAttack() {
    Player player;
    Boss foe;
    Battle battle;

    // Leave the enemy with only 1 HP.
    foe.damage(foe.hp() - 1);
    assert(foe.hp() == 1);

    int oldHp = player.hp();

    battle.play(player, foe, false, false);

    assert(!foe.alive());
    assert(foe.hp() == 0);
    assert(player.hp() == oldHp);
}

void testLethalEnemyAttack() {
    Player player;
    Boss foe;
    Battle battle;

    // Leave the player with only 1 HP.
    player.damage(player.hp() - 1);

    battle.play(player, foe, false, false);

    assert(!player.alive());
    assert(player.hp() == 0);
}

void testTurnProgression() {
    Player player;
    Boss foe;
    Battle battle;

    assert(battle.turn() == 1);

    battle.play(player, foe, false, false);
    assert(battle.turn() == 2);

    battle.play(player, foe, true, false);
    assert(battle.turn() == 3);

    foe.damage(foe.hp());

    battle.play(player, foe, false, false);
    assert(battle.turn() == 3);
}

int main() {
    testNormalAttack();
    testClawAttack();
    testGuard();
    testChargedAttackDamage();
    testGuardAgainstChargedAttack();
    testDefeatedMonster();
    testDefeatedPlayer();
    testLethalAttack();
    testLethalEnemyAttack();
    testTurnProgression();

    std::cout << "All battle tests passed!" << std::endl;
    return 0;
}
