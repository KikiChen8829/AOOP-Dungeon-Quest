#include "Inventory.h"
#include <cassert>
#include <iostream>

void testInitialInventory() {
    Inventory inventory;

    assert(inventory.potions() == 2);
    assert(inventory.weapon() == 0);
}

void testCollectPotion() {
    Inventory inventory;

    inventory.collect(Item::Potion);

    assert(inventory.potions() == 3);
    assert(inventory.weapon() == 0);
}

void testCollectChest() {
    Inventory inventory;

    inventory.collect(Item::Chest);

    assert(inventory.potions() == 3);
    assert(inventory.weapon() == 1);

    inventory.collect(Item::Chest);

    assert(inventory.potions() == 4);
    assert(inventory.weapon() == 2);
}

void testConsumePotion() {
    Inventory inventory;

    assert(inventory.consume());
    assert(inventory.potions() == 1);

    assert(inventory.consume());
    assert(inventory.potions() == 0);

    assert(!inventory.consume());
    assert(inventory.potions() == 0);
}

void testRestockAfterEmpty() {
    Inventory inventory;

    inventory.consume();
    inventory.consume();

    assert(!inventory.consume());

    inventory.collect(Item::Potion);

    assert(inventory.potions() == 1);
    assert(inventory.consume());
    assert(inventory.potions() == 0);
}


void testMixedInventoryOperations() {
    Inventory inventory;

    inventory.collect(Item::Chest);
    inventory.collect(Item::Potion);
    inventory.collect(Item::Chest);

    assert(inventory.weapon() == 2);
    assert(inventory.potions() == 5);

    for (int i = 0; i < 5; ++i) {
        assert(inventory.consume());
        assert(inventory.weapon() == 2);
        assert(inventory.potions() == 4 - i);
    }

    assert(!inventory.consume());
    assert(inventory.weapon() == 2);

    inventory.collect(Item::Chest);

    assert(inventory.weapon() == 3);
    assert(inventory.potions() == 1);

    assert(inventory.consume());
    assert(inventory.potions() == 0);
    assert(inventory.weapon() == 3);
}

int main() {
    testMixedInventoryOperations();
    testInitialInventory();
    testCollectPotion();
    testCollectChest();
    testConsumePotion();
    testRestockAfterEmpty();

    std::cout << "All inventory tests passed!" << std::endl;
    return 0;
}
