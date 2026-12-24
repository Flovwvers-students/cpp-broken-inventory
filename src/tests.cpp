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

    Item negativeQuantityItem("Negative", -5);
    assert(negativeQuantityItem.GetQuantity() == 0);

    sword.SetQuantity(-3);
    assert(sword.GetQuantity() == 0);

    assert(emptyNameItem.Use() == "Item: ");
    assert(shield.Use() == "Equip: Shield");

    Weapon otherSword("Sword", 5, 20);
    Inventory inventory;
    assert(inventory.GetSize() == 0);

    assert(!inventory.Add(nullptr));
    assert(inventory.Add(&sword));
    assert(!inventory.Add(&sword));
    assert(inventory.GetSize() == 1);

    assert(inventory.Add(&otherSword));
    assert(inventory.GetSize() == 2);

    assert(inventory.Add(&shield));
    assert(inventory.GetSize() == 3);

    assert(inventory.At(0) == &sword);
    assert(inventory.At(3) == nullptr);
    assert(inventory.At(100) == nullptr);

    assert(inventory.Find("Sword") == &sword);
    assert(inventory.Find("sword") == nullptr);
    assert(inventory.Find("Unknown") == nullptr);

    Inventory emptyInventory;
    const std::vector<std::string> emptyMessages = emptyInventory.UseAll();
    assert(emptyMessages.empty());

    Potion firstPotion("P1", 2, 5);
    Potion secondPotion("P2", 1, 5);
    Inventory useInventory;
    static_cast<void>(useInventory.Add(&sword));
    static_cast<void>(useInventory.Add(&firstPotion));
    static_cast<void>(useInventory.Add(&secondPotion));

    const std::vector<std::string> messages = useInventory.UseAll();
    assert(messages.size() == 3);
    assert(messages[0] == "Attack: Sword");
    assert(messages[1] == "Drink: P1");
    assert(messages[2] == "Drink: P2");
    assert(firstPotion.GetQuantity() == 1);
    assert(secondPotion.GetQuantity() == 0);
    assert(secondPotion.Use() == "Empty: P2");
    assert(secondPotion.GetQuantity() == 0);

    assert(sword.GetQuantity() == 0);
    assert(shield.GetQuantity() == 1);

    Weapon firstWeapon("W1", 1, 1);
    Weapon secondWeapon("W2", 1, 1);
    Weapon thirdWeapon("W3", 1, 1);
    Inventory removeInventory;

    static_cast<void>(removeInventory.Add(&firstWeapon));
    static_cast<void>(removeInventory.Add(&secondWeapon));
    static_cast<void>(removeInventory.Add(&thirdWeapon));
    assert(removeInventory.GetSize() == 3);

    assert(removeInventory.Remove(1));
    assert(removeInventory.GetSize() == 2);
    assert(removeInventory.At(0) == &firstWeapon);
    assert(removeInventory.At(1) == &thirdWeapon);

    assert(removeInventory.Remove(0));
    assert(removeInventory.GetSize() == 1);
    assert(removeInventory.At(0) == &thirdWeapon);

    assert(removeInventory.Remove(0));
    assert(removeInventory.GetSize() == 0);

    assert(!removeInventory.Remove(5));
    assert(removeInventory.GetSize() == 0);

    static_cast<void>(removeInventory.Add(&thirdWeapon));
    assert(removeInventory.GetSize() == 1);
    removeInventory.Clear();
    assert(removeInventory.GetSize() == 0);
    assert(thirdWeapon.GetName() == "W3");
    removeInventory.Clear();
    assert(removeInventory.GetSize() == 0);

    std::cout << "All tests passed successfully!" << std::endl;
    return 0;
}
