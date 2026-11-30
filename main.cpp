#include "inventory.hpp"
#include <iostream>

int main() {
    Weapon sword("Sword", 1, 10);
    Armor shield("Shield", 1, 5);
    Potion potion("Health", 2, 20);

    Inventory inventory;
    inventory.add(&sword);
    inventory.add(&shield);
    inventory.add(&potion);

    for (const auto& message : inventory.useAll()) {
        std::cout << message << '\n';
    }
    std::cout << "Objects: " << inventory.size() << '\n';

    Item* foundPotion = inventory.find("Health");
    if (foundPotion != nullptr) {
        std::cout << "Direct Item* call: " << foundPotion->use() << '\n';
        std::cout << "Direct Item* call (empty): " << foundPotion->use() << '\n';
    }

    inventory.clear();
    std::cout << "After clear, objects: " << inventory.size()
              << ", sword still alive: " << sword.use() << '\n';
}