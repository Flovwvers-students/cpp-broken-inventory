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
    inventory.Add(&sword);
    inventory.Add(&shield);
    inventory.Add(&potion);

    for (const auto& message : inventory.UseAll())
    {
        std::cout << message << '\n';
    }
    std::cout << "Objects: " << inventory.GetSize() << '\n';

    Item* foundPotion = inventory.Find("Health");
    if (foundPotion != nullptr)
    {
        std::cout << "Direct Item* call: " << foundPotion->Use() << '\n';
        std::cout << "Direct Item* call (empty): " << foundPotion->Use() << '\n';
    }

    inventory.Clear();
    std::cout << "After clear, objects: " << inventory.GetSize()
              << ", sword still alive: " << sword.Use() << '\n';
}