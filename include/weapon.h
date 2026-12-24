#pragma once

#include "item.h"

#include <string>

class Weapon final : public Item
{
public:
    Weapon(const std::string& name, int quantity, int damage);

    [[nodiscard]] int GetDamage() const;

    [[nodiscard]] std::string Use() override;

private:
    int m_damage;
};
