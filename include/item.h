#pragma once

#include <string>

class Item
{
public:
    Item(const std::string& name, int quantity);

    virtual ~Item() = default;

    [[nodiscard]] const std::string& GetName() const;
    [[nodiscard]] int GetQuantity() const;

    void SetQuantity(int value);

    [[nodiscard]] virtual std::string Use();

private:
    std::string m_name;
    int m_quantity;
};
