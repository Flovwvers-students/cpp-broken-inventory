#pragma once

#include "item.h"

#include <string>

class Potion : public Item
{
public:
    Potion(std::string name, int quantity, int healing);

    ~Potion() override = default;

    [[nodiscard]] int GetHealing() const noexcept;

    std::string Use() override;

private:
    int m_healing = 0;
};