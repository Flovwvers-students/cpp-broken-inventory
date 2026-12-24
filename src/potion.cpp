#include "potion.h"

Potion::Potion(const std::string& name, int quantity, int healing)
    : Item(name, quantity), m_healing(healing < 0 ? 0 : healing)
{
}

int Potion::GetHealing() const
{
    return m_healing;
}

std::string Potion::Use()
{
    if (GetQuantity() == 0)
    {
        return "Empty: " + GetName();
    }

    SetQuantity(GetQuantity() - 1);
    return "Drink: " + GetName();
}
