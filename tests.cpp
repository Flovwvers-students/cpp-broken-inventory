#include "armor.h"
#include "inventory.h"
#include "item.h"
#include "potion.h"
#include "weapon.h"

#include <iostream>
#include <string>
#include <vector>

int failures = 0;

void Check(bool condition, const char* label)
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
    Inventory inv;

    Check(inv.Size() == 0, "empty size");
    Check(inv.Add(&sword), "add weapon");
    Check(inv.Size() == 1, "one object");

    Item* base = &sword;
    Check(base->Use() == "Attack: Sword", "virtual dispatch weapon");

    Check(!inv.Add(nullptr), "add nullptr");
    Check(!inv.Add(&sword), "add duplicate address");
    Check(inv.Size() == 1, "size after duplicate rejected");

    Weapon sword2("Sword", 1, 5);
    Check(inv.Add(&sword2), "add different object with same name");
    Check(inv.Size() == 2, "size after same name");

    Check(inv.Find("Sword") == &sword, "find returns first matching");
    Check(inv.Find("Nonexistent") == nullptr, "find missing returns nullptr");

    Check(inv.At(0) == &sword, "at index 0");
    Check(inv.At(1) == &sword2, "at index 1");
    Check(inv.At(99) == nullptr, "at out of range returns nullptr");

    Check(inv.Remove(0), "remove first");
    Check(inv.Size() == 1, "size after remove first");
    Check(inv.At(0) == &sword2, "order preserved after remove first");

    Check(!inv.Remove(99), "remove invalid index");

    inv.Clear();
    Check(inv.Size() == 0, "clear empties inventory");
    inv.Clear();
    Check(inv.Size() == 0, "clear twice safe");

    Inventory emptyInv;
    Check(emptyInv.At(0) == nullptr, "at on empty returns nullptr");
    Check(emptyInv.Remove(0) == false, "remove on empty returns false");
    Check(emptyInv.Find("Anything") == nullptr, "find on empty returns nullptr");
    Check(emptyInv.UseAll().empty(), "useAll on empty returns empty vector");

    Weapon negativeDamage("NegWeapon", 1, -10);
    Armor negativeDefense("NegArmor", 1, -5);
    Potion negativeHealing("NegPotion", 1, -20);
    Check(negativeDamage.GetDamage() == 0, "negative damage becomes 0");
    Check(negativeDefense.GetDefense() == 0, "negative defense becomes 0");
    Check(negativeHealing.GetHealing() == 0, "negative healing becomes 0");

    Item zeroItem("ZeroItem", -5);
    Check(zeroItem.GetQuantity() == 0, "negative quantity becomes 0");
    zeroItem.SetQuantity(-3);
    Check(zeroItem.GetQuantity() == 0, "negative setQuantity becomes 0");

    Potion emptyPotion("EmptyPotion", 0, 10);
    Check(emptyPotion.Use() == "Empty: EmptyPotion", "potion empty use");
    Check(emptyPotion.GetQuantity() == 0, "potion empty quantity stays 0");

    Potion onePotion("OnePotion", 1, 10);
    Check(onePotion.Use() == "Drink: OnePotion", "potion drink use");
    Check(onePotion.GetQuantity() == 0, "potion quantity decremented");

    Inventory midInv;
    Weapon w1("W1", 1, 1);
    Weapon w2("W2", 1, 2);
    Weapon w3("W3", 1, 3);
    midInv.Add(&w1);
    midInv.Add(&w2);
    midInv.Add(&w3);
    Check(midInv.Remove(1), "remove middle");
    Check(midInv.Size() == 2, "size after remove middle");
    Check(midInv.At(0) == &w1, "first stays");
    Check(midInv.At(1) == &w3, "last shifts left");

    Inventory lastInv;
    lastInv.Add(&w1);
    lastInv.Add(&w2);
    Check(lastInv.Remove(1), "remove last");
    Check(lastInv.Size() == 1, "size after remove last");
    Check(lastInv.At(0) == &w1, "first stays after remove last");

    Check(sword.Use() == "Attack: Sword", "item use does not change quantity");
    Check(sword.GetQuantity() == 1, "weapon quantity unchanged");

    Item plainItem("Plain", 1);
    Item* itemBase = &plainItem;
    Check(itemBase->Use() == "Item: Plain", "Item::use via Item*");

    Item* armorBase = &shield;
    Check(armorBase->Use() == "Equip: Shield", "Armor::use via Item*");

    Item* weaponBase = &sword;
    Check(weaponBase->Use() == "Attack: Sword", "Weapon::use via Item*");

    Item emptyNameItem("", 1);
    Check(emptyNameItem.GetName() == "", "empty name saved");
    Check(emptyNameItem.Use() == "Item: ", "empty name use");

    Item zeroQuantityItem("ZeroQ", 0);
    Check(zeroQuantityItem.Use() == "Item: ZeroQ", "Item zero quantity use");
    Check(zeroQuantityItem.GetQuantity() == 0, "Item zero quantity unchanged");

    Weapon zeroWeapon("ZeroW", 0, 5);
    Check(zeroWeapon.Use() == "Attack: ZeroW", "Weapon zero quantity use");
    Check(zeroWeapon.GetQuantity() == 0, "Weapon zero quantity unchanged");

    Armor zeroArmor("ZeroA", 0, 5);
    Check(zeroArmor.Use() == "Equip: ZeroA", "Armor zero quantity use");
    Check(zeroArmor.GetQuantity() == 0, "Armor zero quantity unchanged");

    Inventory useAllInv;
    Weapon uaWeapon("UAWeapon", 1, 10);
    Armor uaArmor("UAArmor", 1, 5);
    Potion uaPotion("UAPotion", 1, 20);
    useAllInv.Add(&uaWeapon);
    useAllInv.Add(&uaArmor);
    useAllInv.Add(&uaPotion);

    std::vector<std::string> useAllMessages = useAllInv.UseAll();
    Check(useAllMessages.size() == 3, "useAll size");
    Check(useAllMessages[0] == "Attack: UAWeapon", "useAll weapon first");
    Check(useAllMessages[1] == "Equip: UAArmor", "useAll armor second");
    Check(useAllMessages[2] == "Drink: UAPotion", "useAll potion third");
    Check(uaPotion.GetQuantity() == 0, "useAll potion quantity decremented");

    Potion twicePotion("Twice", 2, 10);
    Inventory twiceInv;
    twiceInv.Add(&twicePotion);
    twiceInv.UseAll();
    Check(twicePotion.GetQuantity() == 1, "useAll calls each exactly once");

    std::cout << "Failures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
