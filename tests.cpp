#include "armor.hpp"
#include "inventory.hpp"
#include "potion.hpp"
#include "weapon.hpp"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char* label) {
    if (!condition) {
        std::cerr << "FAIL: " << label << '\n';
        ++failures;
    }
}

void testItemsAndPolymorphism() {
    Item raw("Stone", -5);
    check(raw.name() == "Stone", "item name preserved");
    check(raw.quantity() == 0, "negative item quantity clamped to 0");
    raw.setQuantity(-10);
    check(raw.quantity() == 0, "setQuantity negative clamped to 0");
    raw.setQuantity(0);
    check(raw.use() == "Item: Stone", "item use message");
    check(raw.quantity() == 0, "item use does not change zero quantity");

    Item emptyName("", 3);
    check(emptyName.name().empty(), "empty name preserved");
    check(emptyName.use() == "Item: ", "empty name use message");

    Weapon sword("Sword", 0, -15);
    check(sword.damage() == 0, "negative weapon damage clamped to 0");
    Armor shield("Shield", 1, -7);
    check(shield.defense() == 0, "negative armor defense clamped to 0");
    Potion potion("Health", 2, -20);
    check(potion.healing() == 0, "negative potion healing clamped to 0");

    Item* baseWeapon = &sword;
    Item* baseArmor = &shield;
    Item* basePotion = &potion;

    check(baseWeapon->use() == "Attack: Sword", "virtual dispatch weapon");
    check(sword.quantity() == 0, "weapon use keeps zero quantity");
    check(baseArmor->use() == "Equip: Shield", "virtual dispatch armor");
    check(shield.quantity() == 1, "armor use keeps quantity");

    check(basePotion->use() == "Drink: Health", "potion use first drink");
    check(potion.quantity() == 1, "potion quantity decremented to 1");
    check(basePotion->use() == "Drink: Health", "potion use second drink");
    check(potion.quantity() == 0, "potion quantity decremented to 0");
    check(basePotion->use() == "Empty: Health", "potion use when empty");
    check(potion.quantity() == 0, "potion quantity stays 0 when empty");
}

void testInventoryAddSizeAtFind() {
    Weapon sword1("Blade", 1, 10);
    Weapon sword2("Blade", 2, 12);
    Armor shield("Shield", 1, 5);
    Potion potion("Mana", 1, 15);

    Inventory inv;
    check(inv.size() == 0, "empty size");
    check(inv.at(0) == nullptr, "at on empty inventory");
    check(inv.find("Blade") == nullptr, "find on empty inventory");
    check(inv.useAll().empty(), "useAll on empty inventory");

    check(!inv.add(nullptr), "add nullptr rejected");
    check(inv.size() == 0, "size unchanged after nullptr");

    check(inv.add(&sword1), "add sword1");
    check(!inv.add(&sword1), "duplicate pointer rejected");
    check(inv.size() == 1, "size is 1 after duplicate");

    check(inv.add(&sword2), "different object with same name allowed");
    check(inv.add(&shield), "add shield");
    check(inv.add(&potion), "add potion");
    check(inv.size() == 4, "size counts objects, not quantities");

    check(inv.at(0) == &sword1, "at(0)");
    check(inv.at(1) == &sword2, "at(1)");
    check(inv.at(2) == &shield, "at(2)");
    check(inv.at(3) == &potion, "at(3)");
    check(inv.at(4) == nullptr, "at out of range");
    check(inv.at(std::numeric_limits<std::size_t>::max()) == nullptr, "at max size_t");

    check(inv.find("Blade") == &sword1, "find returns first matching object");
    check(inv.find("blade") == nullptr, "find is case sensitive");
    check(inv.find("Shield") == &shield, "find shield");
    check(inv.find("Unknown") == nullptr, "find missing returns nullptr");
}

void testUseAllRemoveAndClear() {
    Weapon sword("Sword", 1, 10);
    Armor shield("Shield", 1, 5);
    Potion potion("Health", 1, 20);

    Inventory inv;
    inv.add(&sword);
    inv.add(&shield);
    inv.add(&potion);

    std::vector<std::string> messages = inv.useAll();
    check(messages.size() == 3, "useAll returns 3 messages");
    check(messages[0] == "Attack: Sword", "useAll[0]");
    check(messages[1] == "Equip: Shield", "useAll[1]");
    check(messages[2] == "Drink: Health", "useAll[2]");
    check(potion.quantity() == 0, "useAll decremented potion quantity");

    check(!inv.remove(3), "remove out of range");
    check(!inv.remove(100), "remove far out of range");
    check(inv.size() == 3, "size unchanged after invalid remove");

    check(inv.remove(1), "remove middle element");
    check(inv.size() == 2, "size after remove middle");
    check(inv.at(0) == &sword && inv.at(1) == &potion, "order preserved after remove middle");

    check(inv.remove(0), "remove first element");
    check(inv.size() == 1, "size after remove first");
    check(inv.at(0) == &potion, "order preserved after remove first");

    check(inv.remove(0), "remove last remaining element");
    check(inv.size() == 0, "size after remove last");
    check(!inv.remove(0), "remove from empty inventory");

    inv.add(&sword);
    inv.add(&shield);
    inv.clear();
    check(inv.size() == 0, "size after clear");
    check(inv.at(0) == nullptr, "at(0) after clear");
    inv.clear();
    check(inv.size() == 0, "second clear is safe");
    check(sword.name() == "Sword" && shield.name() == "Shield", "objects outlive clear");
}

}  // namespace

int main() {
    testItemsAndPolymorphism();
    testInventoryAddSizeAtFind();
    testUseAllRemoveAndClear();
    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
