#include "armor.h"

#include <algorithm>
#include <utility>

Armor::Armor(std::string name, int quantity, int defense)
    : Item(std::move(name), quantity), m_defense(std::max(0, defense))
{
}

int Armor::GetDefense() const noexcept
{
    return m_defense;
}

std::string Armor::Use()
{
    return "Equip: " + GetName();
}