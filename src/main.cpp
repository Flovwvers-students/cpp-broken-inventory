#include "armor.h"
#include "inventory.h"
#include "potion.h"
#include "weapon.h"

#include <iostream>

int main()
{
    Weapon sword("Sword", 1, 10);
    Armor shield("Shield", 1, 5);
    Potion potion("Health", 2, 20);
    Inventory inventory;

    static_cast<void>(inventory.Add(&sword));
    static_cast<void>(inventory.Add(&shield));
    static_cast<void>(inventory.Add(&potion));

    for (const auto& message : inventory.UseAll())
    {
        std::cout << message << '\n';
    }

    std::cout << "Objects: " << inventory.GetSize() << '\n';

    Item* const base = &sword;
    std::cout << "Polymorphism check: " << base->Use() << '\n';

    return 0;
}
