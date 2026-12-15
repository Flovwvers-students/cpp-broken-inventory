#pragma once

#include "item.h"

#include <string>

class Armor : public Item
{
public:
    Armor(std::string name, int quantity, int defense);

    ~Armor() override = default;

    [[nodiscard]] int GetDefense() const noexcept;

    std::string Use() override;

private:
    int m_defense = 0;
};