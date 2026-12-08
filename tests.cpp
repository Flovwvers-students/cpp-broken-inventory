#include "inventory.hpp"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

int failures = 0;

void check(bool condition, const char* label) {
    if (!condition) {
        std::cerr << "FAIL: " << label << '\n';
        ++failures;
    }
}

void testItemsAndPolymorphism() {
    Item plain("Torch", 3);
    check(plain.name() == "Torch", "item name");
    check(plain.quantity() == 3, "item quantity");
    check(plain.use() == "Item: Torch", "item use");
    check(plain.quantity() == 3, "item use keeps quantity");

    Item negativeItem("", -5);
    check(negativeItem.name().empty(), "empty name preserved");
    check(negativeItem.quantity() == 0, "negative ctor quantity -> 0");
    check(negativeItem.use() == "Item: ", "item use with empty name and zero qty");
    check(negativeItem.quantity() == 0, "item use keeps zero quantity");

    plain.setQuantity(7);
    check(plain.quantity() == 7, "setQuantity positive");
    plain.setQuantity(-10);
    check(plain.quantity() == 0, "setQuantity negative -> 0");

    Weapon sword("Sword", 0, -15);
    check(sword.damage() == 0, "negative weapon damage -> 0");
    check(sword.quantity() == 0, "weapon zero quantity");
    Item* swordPtr = &sword;
    check(swordPtr->use() == "Attack: Sword", "weapon use via Item*");
    check(sword.quantity() == 0, "weapon use keeps zero quantity");

    Weapon axe("Axe", 2, 12);
    check(axe.damage() == 12, "positive weapon damage");
    check(axe.use() == "Attack: Axe", "weapon use");
    check(axe.quantity() == 2, "weapon use keeps positive quantity");

    Armor shield("Shield", -3, -8);
    check(shield.quantity() == 0, "negative armor quantity -> 0");
    check(shield.defense() == 0, "negative armor defense -> 0");
    Item* shieldPtr = &shield;
    check(shieldPtr->use() == "Equip: Shield", "armor use via Item*");
    check(shield.quantity() == 0, "armor use keeps zero quantity");

    Armor helmet("Helmet", 4, 9);
    check(helmet.defense() == 9, "positive armor defense");
    check(helmet.use() == "Equip: Helmet", "armor use");
    check(helmet.quantity() == 4, "armor use keeps positive quantity");

    Potion heal("Health", 2, 25);
    check(heal.healing() == 25, "positive potion healing");
    Item* healPtr = &heal;
    check(healPtr->use() == "Drink: Health", "potion first drink via Item*");
    check(heal.quantity() == 1, "potion decremented to 1");
    check(healPtr->use() == "Drink: Health", "potion second drink via Item*");
    check(heal.quantity() == 0, "potion decremented to 0");
    check(healPtr->use() == "Empty: Health", "potion empty message");
    check(heal.quantity() == 0, "potion stays at 0");

    Potion badPotion("Mana", -4, -30);
    check(badPotion.quantity() == 0, "negative potion quantity -> 0");
    check(badPotion.healing() == 0, "negative potion healing -> 0");
    check(badPotion.use() == "Empty: Mana", "zero-init potion empty");
    check(badPotion.quantity() == 0, "zero-init potion stays 0");
}

void testEmptyInventory() {
    Inventory inv;
    check(inv.size() == 0, "empty inventory size");
    check(inv.at(0) == nullptr, "empty at(0)");
    check(inv.at(std::numeric_limits<std::size_t>::max()) == nullptr, "empty at(max)");
    check(inv.find("Sword") == nullptr, "empty find");
    check(!inv.remove(0), "empty remove(0)");
    check(inv.useAll().empty(), "empty useAll");
    inv.clear();
    check(inv.size() == 0, "clear on empty inventory");
}

void testAddSizeAtAndFind() {
    Weapon sword1("Sword", 5, 10);
    Weapon sword2("Sword", 3, 20);
    Armor shield("Shield", 10, 7);
    Item emptyName("", 4);

    Inventory inv;
    check(!inv.add(nullptr), "reject nullptr");
    check(inv.size() == 0, "size unchanged after nullptr");

    check(inv.add(&sword1), "add sword1");
    check(!inv.add(&sword1), "reject duplicate address");
    check(inv.size() == 1, "size unchanged after duplicate");

    check(inv.add(&shield), "add shield");
    check(inv.add(&sword2), "allow different object with same name");
    check(inv.add(&emptyName), "add empty-named item");

    check(inv.size() == 4, "size counts objects not quantities");

    check(inv.at(0) == &sword1, "at(0)");
    check(inv.at(1) == &shield, "at(1)");
    check(inv.at(2) == &sword2, "at(2)");
    check(inv.at(3) == &emptyName, "at(3)");
    check(inv.at(4) == nullptr, "at(size) out of range");
    check(inv.at(std::numeric_limits<std::size_t>::max()) == nullptr, "at(max) out of range");

    check(inv.find("Sword") == &sword1, "find returns first matching object");
    check(inv.find("sword") == nullptr, "find is case-sensitive");
    check(inv.find("SWORD") == nullptr, "find uppercase mismatch");
    check(inv.find("Shield") == &shield, "find shield");
    check(inv.find("") == &emptyName, "find empty name");
    check(inv.find("Unknown") == nullptr, "find missing returns nullptr");
}

void testRemoveUseAllAndClear() {
    Weapon first("First", 1, 5);
    Armor middle("Middle", 1, 5);
    Potion last("Last", 1, 10);
    Weapon extra("Extra", 1, 7);

    Inventory inv;
    inv.add(&first);
    inv.add(&middle);
    inv.add(&last);
    inv.add(&extra);

    const std::vector<std::string> expectedFirst = {
        "Attack: First",
        "Equip: Middle",
        "Drink: Last",
        "Attack: Extra"
    };
    std::vector<std::string> firstPass = inv.useAll();
    check(firstPass == expectedFirst, "useAll first pass matches expected messages");
    check(last.quantity() == 0, "useAll decremented potion once");

    const std::vector<std::string> expectedSecond = {
        "Attack: First",
        "Equip: Middle",
        "Empty: Last",
        "Attack: Extra"
    };
    std::vector<std::string> secondPass = inv.useAll();
    check(secondPass == expectedSecond, "useAll second pass matches expected messages");

    check(!inv.remove(4), "remove out of range (size)");
    check(!inv.remove(std::numeric_limits<std::size_t>::max()), "remove out of range (max)");
    check(inv.size() == 4, "size unchanged after invalid remove");

    check(inv.remove(1), "remove middle");
    check(inv.size() == 3, "size after remove middle");
    check(inv.at(0) == &first && inv.at(1) == &last && inv.at(2) == &extra,
          "order preserved after remove middle");
    check(middle.use() == "Equip: Middle", "removed object stays alive");

    check(inv.remove(0), "remove first");
    check(inv.size() == 2, "size after remove first");
    check(inv.at(0) == &last && inv.at(1) == &extra,
          "order preserved after remove first");

    check(inv.remove(1), "remove last");
    check(inv.size() == 1, "size after remove last");
    check(inv.at(0) == &last, "remaining element after remove last");

    // Удаление единственного оставшегося
    check(inv.remove(0), "remove sole remaining");
    check(inv.size() == 0, "empty after removing all");
    check(!inv.remove(0), "remove from now-empty fails");

    inv.add(&first);
    inv.add(&middle);
    inv.clear();
    check(inv.size() == 0, "size 0 after clear");
    check(inv.at(0) == nullptr, "at(0) nullptr after clear");
    inv.clear();
    check(inv.size() == 0, "second clear is safe");
    check(first.use() == "Attack: First", "object alive after clear");
}

int main() {
    Weapon sword("Sword", 1, 10);
    Armor shield("Shield", 1, 5);
    Potion potion("Health", 2, 20);
    Inventory inv;
    check(inv.size() == 0, "empty size");
    check(inv.add(&sword), "add weapon");
    check(inv.size() == 1, "one object");
    Item* base = &sword;
    check(base->use() == "Attack: Sword", "virtual dispatch weapon");

    testItemsAndPolymorphism();
    testEmptyInventory();
    testAddSizeAtAndFind();
    testRemoveUseAllAndClear();

    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}