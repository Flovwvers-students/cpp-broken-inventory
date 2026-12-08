#pragma once

#include "item.h"

class Weapon final : public Item
{
public:
    Weapon(const std::string& name, int quantity, int damage)
        : Item(name, quantity)
        , m_damage(damage < 0 ? 0 : damage)
    {
    }

    ~Weapon() override = default;

    [[nodiscard]] int GetDamage() const noexcept
    {
        return m_damage;
    }

    [[nodiscard]] std::string Use() override
    {
        return "Attack: " + GetName();
    }

private:
    int m_damage = 0;
};
