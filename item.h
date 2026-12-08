#pragma once

#include <string>

class Item
{
public:
    Item(const std::string& name, int quantity)
        : m_name(name)
        , m_quantity(quantity < 0 ? 0 : quantity)
    {
    }

    virtual ~Item() = default;

    [[nodiscard]] const std::string& GetName() const noexcept
    {
        return m_name;
    }

    [[nodiscard]] int GetQuantity() const noexcept
    {
        return m_quantity;
    }

    void SetQuantity(int value)
    {
        m_quantity = value < 0 ? 0 : value;
    }

    [[nodiscard]] virtual std::string Use()
    {
        return "Item: " + m_name;
    }

private:
    std::string m_name;
    int m_quantity = 0;
};
