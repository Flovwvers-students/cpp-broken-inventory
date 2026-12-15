#pragma once

#include "item.h"

#include <string>

class Weapon : public Item
{
public:
    Weapon(std::string name, int quantity, int damage);

    ~Weapon() override = default;

    [[nodiscard]] int GetDamage() const noexcept;

    std::string Use() override;

private:
    int m_damage = 0;
};