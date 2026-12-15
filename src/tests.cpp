#include "armor.h"
#include "inventory.h"
#include "item.h"
#include "potion.h"
#include "weapon.h"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

void Check(bool condition, const char* label, int& failures)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << label << '\n';
        ++failures;
    }
}

void TestItemsAndPolymorphism(int& failures)
{
    Item plain("Torch", 3);
    Check(plain.GetName() == "Torch", "item name", failures);
    Check(plain.GetQuantity() == 3, "item quantity", failures);
    Check(plain.Use() == "Item: Torch", "item use", failures);
    Check(plain.GetQuantity() == 3, "item use keeps quantity", failures);

    Item negativeItem("", -5);
    Check(negativeItem.GetName().empty(), "empty name preserved", failures);
    Check(negativeItem.GetQuantity() == 0, "negative ctor quantity -> 0", failures);
    Check(negativeItem.Use() == "Item: ", "item use with empty name and zero qty", failures);
    Check(negativeItem.GetQuantity() == 0, "item use keeps zero quantity", failures);

    plain.SetQuantity(7);
    Check(plain.GetQuantity() == 7, "SetQuantity positive", failures);
    plain.SetQuantity(-10);
    Check(plain.GetQuantity() == 0, "SetQuantity negative -> 0", failures);

    Weapon sword("Sword", 0, -15);
    Check(sword.GetDamage() == 0, "negative weapon damage -> 0", failures);
    Check(sword.GetQuantity() == 0, "weapon zero quantity", failures);
    Item* swordPtr = &sword;
    Check(swordPtr->Use() == "Attack: Sword", "weapon use via Item*", failures);
    Check(sword.GetQuantity() == 0, "weapon use keeps zero quantity", failures);

    Weapon axe("Axe", 2, 12);
    Check(axe.GetDamage() == 12, "positive weapon damage", failures);
    Check(axe.Use() == "Attack: Axe", "weapon use", failures);
    Check(axe.GetQuantity() == 2, "weapon use keeps positive quantity", failures);

    Armor shield("Shield", -3, -8);
    Check(shield.GetQuantity() == 0, "negative armor quantity -> 0", failures);
    Check(shield.GetDefense() == 0, "negative armor defense -> 0", failures);
    Item* shieldPtr = &shield;
    Check(shieldPtr->Use() == "Equip: Shield", "armor use via Item*", failures);
    Check(shield.GetQuantity() == 0, "armor use keeps zero quantity", failures);

    Armor helmet("Helmet", 4, 9);
    Check(helmet.GetDefense() == 9, "positive armor defense", failures);
    Check(helmet.Use() == "Equip: Helmet", "armor use", failures);
    Check(helmet.GetQuantity() == 4, "armor use keeps positive quantity", failures);

    Potion heal("Health", 2, 25);
    Check(heal.GetHealing() == 25, "positive potion healing", failures);
    Item* healPtr = &heal;
    Check(healPtr->Use() == "Drink: Health", "potion first drink via Item*", failures);
    Check(heal.GetQuantity() == 1, "potion decremented to 1", failures);
    Check(healPtr->Use() == "Drink: Health", "potion second drink via Item*", failures);
    Check(heal.GetQuantity() == 0, "potion decremented to 0", failures);
    Check(healPtr->Use() == "Empty: Health", "potion empty message", failures);
    Check(heal.GetQuantity() == 0, "potion stays at 0", failures);

    Potion badPotion("Mana", -4, -30);
    Check(badPotion.GetQuantity() == 0, "negative potion quantity -> 0", failures);
    Check(badPotion.GetHealing() == 0, "negative potion healing -> 0", failures);
    Check(badPotion.Use() == "Empty: Mana", "zero-init potion empty", failures);
    Check(badPotion.GetQuantity() == 0, "zero-init potion stays at 0", failures);
}
void TestEmptyInventory(int& failures)
{
    Inventory inv;
    Check(inv.GetSize() == 0, "empty inventory size", failures);
    Check(inv.At(0) == nullptr, "empty At(0)", failures);
    Check(inv.At(std::numeric_limits<std::size_t>::max()) == nullptr, "empty At(max)", failures);
    Check(inv.Find("Sword") == nullptr, "empty Find", failures);
    Check(!inv.Remove(0), "empty Remove(0)", failures);
    Check(inv.UseAll().empty(), "empty UseAll", failures);
    inv.Clear();
    Check(inv.GetSize() == 0, "Clear on empty inventory", failures);
}

void TestAddSizeAtAndFind(int& failures)
{
    Weapon sword1("Sword", 5, 10);
    Weapon sword2("Sword", 3, 20);
    Armor shield("Shield", 10, 7);
    Item emptyName("", 4);

    Inventory inv;
    Check(!inv.Add(nullptr), "reject nullptr", failures);
    Check(inv.GetSize() == 0, "size unchanged after nullptr", failures);

    Check(inv.Add(&sword1), "add sword1", failures);
    Check(!inv.Add(&sword1), "reject duplicate address", failures);
    Check(inv.GetSize() == 1, "size unchanged after duplicate", failures);

    Check(inv.Add(&shield), "add shield", failures);
    Check(inv.Add(&sword2), "allow different object with same name", failures);
    Check(inv.Add(&emptyName), "add empty-named item", failures);

    Check(inv.GetSize() == 4, "size counts objects not quantities", failures);

    Check(inv.At(0) == &sword1, "At(0)", failures);
    Check(inv.At(1) == &shield, "At(1)", failures);
    Check(inv.At(2) == &sword2, "At(2)", failures);
    Check(inv.At(3) == &emptyName, "At(3)", failures);
    Check(inv.At(4) == nullptr, "At(size) out of range", failures);
    Check(inv.At(std::numeric_limits<std::size_t>::max()) == nullptr, "At(max) out of range", failures);

    Check(inv.Find("Sword") == &sword1, "Find returns first matching object", failures);
    Check(inv.Find("sword") == nullptr, "Find is case-sensitive", failures);
    Check(inv.Find("SWORD") == nullptr, "Find uppercase mismatch", failures);
    Check(inv.Find("Shield") == &shield, "Find shield", failures);
    Check(inv.Find("") == &emptyName, "Find empty name", failures);
    Check(inv.Find("Unknown") == nullptr, "Find missing returns nullptr", failures);
}

void TestRemoveUseAllAndClear(int& failures)
{
    Weapon first("First", 1, 5);
    Armor middle("Middle", 1, 5);
    Potion last("Last", 1, 10);
    Weapon extra("Extra", 1, 7);

    Inventory inv;
    inv.Add(&first);
    inv.Add(&middle);
    inv.Add(&last);
    inv.Add(&extra);

    const std::vector<std::string> expectedFirst = {
        "Attack: First",
        "Equip: Middle",
        "Drink: Last",
        "Attack: Extra"
    };
    std::vector<std::string> firstPass = inv.UseAll();
    Check(firstPass == expectedFirst, "UseAll first pass matches expected messages", failures);
    Check(last.GetQuantity() == 0, "UseAll decremented potion once", failures);

    const std::vector<std::string> expectedSecond = {
        "Attack: First",
        "Equip: Middle",
        "Empty: Last",
        "Attack: Extra"
    };
    std::vector<std::string> secondPass = inv.UseAll();
    Check(secondPass == expectedSecond, "UseAll second pass matches expected messages", failures);

    Check(!inv.Remove(4), "Remove out of range (size)", failures);
    Check(!inv.Remove(std::numeric_limits<std::size_t>::max()), "Remove out of range (max)", failures);
    Check(inv.GetSize() == 4, "size unchanged after invalid Remove", failures);

    Check(inv.Remove(1), "Remove middle", failures);
    Check(inv.GetSize() == 3, "size after Remove middle", failures);
    Check(inv.At(0) == &first && inv.At(1) == &last && inv.At(2) == &extra,
          "order preserved after Remove middle", failures);
    Check(middle.Use() == "Equip: Middle", "removed object stays alive", failures);

    Check(inv.Remove(0), "Remove first", failures);
    Check(inv.GetSize() == 2, "size after Remove first", failures);
    Check(inv.At(0) == &last && inv.At(1) == &extra,
          "order preserved after Remove first", failures);

    Check(inv.Remove(1), "Remove last", failures);
    Check(inv.GetSize() == 1, "size after Remove last", failures);
    Check(inv.At(0) == &last, "remaining element after Remove last", failures);

    Check(inv.Remove(0), "Remove sole remaining", failures);
    Check(inv.GetSize() == 0, "empty after removing all", failures);
    Check(!inv.Remove(0), "Remove from now-empty fails", failures);

    inv.Add(&first);
    inv.Add(&middle);
    inv.Clear();
    Check(inv.GetSize() == 0, "size 0 after Clear", failures);
    Check(inv.At(0) == nullptr, "At(0) nullptr after Clear", failures);
    inv.Clear();
    Check(inv.GetSize() == 0, "second Clear is safe", failures);
    Check(first.Use() == "Attack: First", "object alive after Clear", failures);
}

int main()
{
    int failures = 0;

    Weapon sword("Sword", 1, 10);
    Armor shield("Shield", 1, 5);
    Potion potion("Health", 2, 20);
    Inventory inv;
    Check(inv.GetSize() == 0, "empty size", failures);
    Check(inv.Add(&sword), "add weapon", failures);
    Check(inv.GetSize() == 1, "one object", failures);
    Item* base = &sword;
    Check(base->Use() == "Attack: Sword", "virtual dispatch weapon", failures);

    TestItemsAndPolymorphism(failures);
    TestEmptyInventory(failures);
    TestAddSizeAtAndFind(failures);
    TestRemoveUseAllAndClear(failures);

    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}