#include "item.h"

#include <algorithm>
#include <utility>

Item::Item(std::string name, int quantity)
    : m_name(std::move(name)), m_quantity(std::max(0, quantity))
{
}

const std::string& Item::GetName() const noexcept
{
    return m_name;
}

int Item::GetQuantity() const noexcept
{
    return m_quantity;
}

void Item::SetQuantity(int quantity)
{
    m_quantity = std::max(0, quantity);
}

std::string Item::Use()
{
    return "Item: " + m_name;
}