#include "armor.hpp"
#include "inventory.hpp"
#include "potion.hpp"
#include "weapon.hpp"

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

    Item* base = &potion;
    std::cout << "Direct Item* call: " << base->use() << '\n';
    std::cout << "Potion left: " << potion.quantity() << '\n';
    std::cout << "Direct Item* call (empty): " << base->use() << '\n';
    std::cout << "Objects: " << inventory.size() << '\n';

    return 0;
}
