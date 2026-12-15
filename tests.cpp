#include "inventory.hpp"

#include <iostream>
#include <vector>

int failures = 0;

void check(bool condition, const char* label)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << label << '\n';
        ++failures;
    }
}

int main()
{
    Weapon sword("Sword", 1, 10);
    Armor shield("Shield", 1, 5);
    Potion potion("Health", 2, 20);
    Potion emptyPotion("EmptyPotion", 0, 15);

    Inventory inv;

    check(inv.size() == 0, "empty size");
    check(inv.at(0) == nullptr, "at empty inventory");
    check(inv.find("Sword") == nullptr, "find in empty inventory");

    std::vector<std::string> messages = inv.useAll();
    check(messages.empty(), "useAll empty inventory");

    Item item("", -5);
    check(item.name() == "", "empty name");
    check(item.quantity() == 0, "negative item quantity");

    item.setQuantity(-10);
    check(item.quantity() == 0, "negative setQuantity");

    Weapon weakWeapon("Weak", 1, -10);
    Armor weakArmor("WeakArmor", 1, -5);
    Potion weakPotion("WeakPotion", 1, -20);

    check(weakWeapon.damage() == 0, "negative damage");
    check(weakArmor.defense() == 0, "negative defense");
    check(weakPotion.healing() == 0, "negative healing");

    check(!inv.add(nullptr), "add nullptr");
    check(inv.size() == 0, "size after nullptr");

    check(inv.add(&sword), "add weapon");
    check(inv.add(&shield), "add armor");
    check(inv.add(&potion), "add potion");
    check(inv.add(&emptyPotion), "add empty potion");

    check(inv.size() == 4, "size counts objects");

    check(!inv.add(&sword), "duplicate address");
    check(inv.size() == 4, "size after duplicate");

    Item* base = &sword;
    check(base->use() == "Attack: Sword", "virtual dispatch weapon");

    base = &shield;
    check(base->use() == "Equip: Shield", "virtual dispatch armor");

    base = &potion;
    check(base->use() == "Drink: Health", "virtual dispatch potion");
    check(potion.quantity() == 1, "potion quantity decreased");

    base = &emptyPotion;
    check(base->use() == "Empty: EmptyPotion", "empty potion use");
    check(emptyPotion.quantity() == 0, "empty potion quantity unchanged");

    sword.setQuantity(0);
    shield.setQuantity(0);

    check(sword.use() == "Attack: Sword", "weapon use at zero");
    check(shield.use() == "Equip: Shield", "armor use at zero");

    check(sword.quantity() == 0, "weapon quantity unchanged");
    check(shield.quantity() == 0, "armor quantity unchanged");

    check(inv.at(0) == &sword, "at first");
    check(inv.at(1) == &shield, "at second");
    check(inv.at(2) == &potion, "at third");
    check(inv.at(4) == nullptr, "at invalid index");

    check(inv.find("Sword") == &sword, "find exact name");
    check(inv.find("Shield") == &shield, "find armor");
    check(inv.find("Unknown") == nullptr, "find missing");
    check(inv.find("sword") == nullptr, "find case sensitive");

    Weapon secondSword("Sword", 1, 50);

    check(inv.add(&secondSword), "add same name");
    check(inv.size() == 5, "same name changes size");
    check(inv.find("Sword") == &sword, "find first same name");

    messages = inv.useAll();

    check(messages.size() == 5, "useAll size");
    check(messages[0] == "Attack: Sword", "useAll weapon");
    check(messages[1] == "Equip: Shield", "useAll armor");
    check(messages[2] == "Drink: Health", "useAll potion");
    check(messages[3] == "Empty: EmptyPotion", "useAll empty potion");
    check(messages[4] == "Attack: Sword", "useAll same name");

    check(potion.quantity() == 0, "useAll decreases potion");

    check(!inv.remove(5), "remove invalid index");
    check(inv.size() == 5, "size after invalid remove");

    check(inv.remove(0), "remove first");
    check(inv.size() == 4, "size after remove first");
    check(inv.at(0) == &shield, "order after remove first");

    check(inv.remove(1), "remove middle");
    check(inv.size() == 3, "size after remove middle");
    check(inv.at(0) == &shield, "first after remove middle");
    check(inv.at(1) == &emptyPotion, "order after remove middle");

    check(inv.remove(inv.size() - 1), "remove last");
    check(inv.size() == 2, "size after remove last");
    check(inv.at(0) == &shield, "first after remove last");
    check(inv.at(1) == &emptyPotion, "last after remove last");

    inv.clear();
    check(inv.size() == 0, "clear inventory");
    check(inv.at(0) == nullptr, "at after clear");

    inv.clear();
    check(inv.size() == 0, "clear empty inventory");

    messages = inv.useAll();
    check(messages.empty(), "useAll after clear");

    check(sword.name() == "Sword", "weapon exists after clear");
    check(potion.name() == "Health", "potion exists after clear");

    std::cout << "Failures: " << failures << '\n';

    return failures == 0 ? 0 : 1;
}