#pragma once

#include "item.h"

class Armor final : public Item
{
public:
    Armor(const std::string& name, int quantity, int defense)
        : Item(name, quantity)
        , m_defense(defense < 0 ? 0 : defense)
    {
    }

    ~Armor() override = default;

    [[nodiscard]] int GetDefense() const noexcept
    {
        return m_defense;
    }

    [[nodiscard]] std::string Use() override
    {
        return "Equip: " + GetName();
    }

private:
    int m_defense = 0;
};
