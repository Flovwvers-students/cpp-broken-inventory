#include "potion.h"

#include <algorithm>
#include <utility>

Potion::Potion(std::string name, int quantity, int healing)
    : Item(std::move(name), quantity), m_healing(std::max(0, healing))
{
}

int Potion::GetHealing() const noexcept
{
    return m_healing;
}

std::string Potion::Use()
{
    if (GetQuantity() <= 0)
    {
        SetQuantity(0);
        return "Empty: " + GetName();
    }

    SetQuantity(GetQuantity() - 1);
    return "Drink: " + GetName();
}