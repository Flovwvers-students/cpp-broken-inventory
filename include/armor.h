#pragma once

#include "item.h"

#include <string>

class Armor final : public Item
{
public:
    Armor(const std::string& name, int quantity, int defense);

    [[nodiscard]] int GetDefense() const;

    [[nodiscard]] std::string Use() override;

private:
    int m_defense;
};
