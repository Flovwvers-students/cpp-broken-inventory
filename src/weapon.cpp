#include "weapon.h"

#include <algorithm>
#include <utility>

Weapon::Weapon(std::string name, int quantity, int damage)
    : Item(std::move(name), quantity), m_damage(std::max(0, damage))
{
}

int Weapon::GetDamage() const noexcept
{
    return m_damage;
}

std::string Weapon::Use()
{
    return "Attack: " + GetName();
}