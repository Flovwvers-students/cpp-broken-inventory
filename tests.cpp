#include "armor.h"
#include "inventory.h"
#include "potion.h"
#include "weapon.h"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    Weapon sword("Sword", 1, -10);
    assert(sword.GetDamage() == 0);
    assert(sword.GetName() == "Sword");

    Armor shield("Shield", 1, -5);
    assert(shield.GetDefense() == 0);

    Potion potion("Potion", 2, -20);
    assert(potion.GetHealing() == 0);

    Item emptyNameItem("", 1);
    assert(emptyNameItem.GetName() == "");

    sword.SetQuantity(-3);
    assert(sword.GetQuantity() == 0);

    assert(emptyNameItem.Use() == "Item: ");
    assert(shield.Use() == "Equip: Shield");

    Inventory inventory;
    assert(inventory.GetSize() == 0);

    assert(inventory.Add(nullptr) == false);
    assert(inventory.Add(&sword) == true);
    assert(inventory.Add(&sword) == false);
    assert(inventory.GetSize() == 1);

    Weapon otherSword("Sword", 5, 20);
    assert(inventory.Add(&otherSword) == true);
    assert(inventory.GetSize() == 2);

    assert(inventory.Add(&shield) == true);
    assert(inventory.GetSize() == 3);

    assert(inventory.At(0) == &sword);
    assert(inventory.At(-1) == nullptr);
    assert(inventory.At(100) == nullptr);

    assert(inventory.Find("Sword") == &sword);
    assert(inventory.Find("Unknown") == nullptr);

    Inventory emptyInventory;
    std::vector<std::string> emptyMessages = emptyInventory.UseAll();
    assert(emptyMessages.empty());

    Potion p1("P1", 2, 5);
    Potion p2("P2", 1, 5);
    Inventory useInventory;
    static_cast<void>(useInventory.Add(&sword));
    static_cast<void>(useInventory.Add(&p1));
    static_cast<void>(useInventory.Add(&p2));

    std::vector<std::string> messages = useInventory.UseAll();
    assert(messages.size() == 3);
    assert(messages[0] == "Attack: Sword");
    assert(messages[1] == "Drink: P1");
    assert(messages[2] == "Drink: P2");
    assert(p1.GetQuantity() == 1);
    assert(p2.GetQuantity() == 0);

    Inventory removeInventory;
    Weapon w1("W1", 1, 1);
    Weapon w2("W2", 1, 1);
    Weapon w3("W3", 1, 1);

    static_cast<void>(removeInventory.Add(&w1));
    static_cast<void>(removeInventory.Add(&w2));
    static_cast<void>(removeInventory.Add(&w3));
    assert(removeInventory.GetSize() == 3);

    assert(removeInventory.Remove(0) == true);
    assert(removeInventory.GetSize() == 2);
    assert(removeInventory.At(0) == &w2);

    assert(removeInventory.Remove(1) == true);
    assert(removeInventory.GetSize() == 1);
    assert(removeInventory.At(0) == &w2);

    assert(removeInventory.Remove(5) == false);
    assert(removeInventory.GetSize() == 1);

    removeInventory.Clear();
    assert(removeInventory.GetSize() == 0);
    removeInventory.Clear();
    assert(removeInventory.GetSize() == 0);

    std::cout << "All tests passed successfully!" << std::endl;
    return 0;
}
