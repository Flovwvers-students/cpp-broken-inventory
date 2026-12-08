#pragma once

#include "item.h"

class Potion final : public Item
{
public:
    Potion(const std::string& name, int quantity, int healing)
        : Item(name, quantity)
        , m_healing(healing < 0 ? 0 : healing)
    {
    }

    ~Potion() override = default;

    [[nodiscard]] int GetHealing() const noexcept
    {
        return m_healing;
    }

    [[nodiscard]] std::string Use() override
    {
        if (GetQuantity() == 0)
        {
            return "Empty: " + GetName();
        }

        SetQuantity(GetQuantity() - 1);
        return "Drink: " + GetName();
    }

private:
    int m_healing = 0;
};
