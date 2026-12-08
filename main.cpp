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

    Item* firstItem = &sword;
    Item* secondItem = &shield;
    Item* thirdItem = &potion;

    std::cout << firstItem->Use() << '\n';
    std::cout << secondItem->Use() << '\n';
    std::cout << thirdItem->Use() << '\n';

    Inventory inventory;
    inventory.Add(&sword);
    inventory.Add(&shield);
    inventory.Add(&potion);

    for (const auto& message : inventory.UseAll())
    {
        std::cout << message << '\n';
    }

    std::cout << "Objects: " << inventory.Size() << '\n';
    return 0;
}
