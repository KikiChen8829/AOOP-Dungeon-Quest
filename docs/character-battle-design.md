# Character and Battle System

Contributor: xinu0726

## 1. Character System

Related files:
- src/Entity.h
- src/Entity.cpp

The character system manages player and monster
attributes, including HP, attack, defense and position.

OOP concepts:
- Encapsulation
- Inheritance
- Polymorphism

Health is bounded between zero and maximum HP.
A character is defeated when its HP reaches zero.

When the player advances to the next floor,
25 HP is restored and defense increases by one.

## 2. Battle System

Related files:
- src/Battle.h
- src/Battle.cpp

The battle system implements turn-based combat.

Normal attack:
Damage = max(1, player attack - monster defense)

Charged claw attack:
Damage = 3 * normal attack damage

Enemy attack:
Damage = max(1, monster attack - player defense)

A charged enemy attack deals double damage.

Guarding prevents charged attack damage,
while guarding against a normal attack costs 2 HP.

Combat stops when either character is defeated.

## 3. Inventory System

Related file:
- src/Inventory.h

The player initially has two potions and weapon level zero.

Collecting a potion increases the potion count.
Collecting a chest increases both the potion count
and weapon level.

Consuming a potion decreases the potion count.
Consumption fails when no potions remain.

## 4. Unit Testing

Additional test files:
- tests/test_entity.cpp
- tests/test_battle.cpp
- tests/test_inventory.cpp

The tests cover character health boundaries,
player advancement, monster attributes,
normal attacks, charged attacks, guarding,
defeated characters and inventory operations.

All three test programs passed in WSL Ubuntu
using the C++17 compiler.

## 5. Running Tests

From the project root:

    g++ -std=c++17 -Isrc tests/test_entity.cpp src/Entity.cpp -o /tmp/test_entity
    /tmp/test_entity

    g++ -std=c++17 -Isrc tests/test_battle.cpp src/Entity.cpp src/Battle.cpp -o /tmp/test_battle
    /tmp/test_battle

    g++ -std=c++17 -Isrc tests/test_inventory.cpp -o /tmp/test_inventory
    /tmp/test_inventory
