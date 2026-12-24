#pragma once

#include "item.h"

#include <string>

class Potion final : public Item
{
public:
    Potion(const std::string& name, int quantity, int healing);

    [[nodiscard]] int GetHealing() const;

    [[nodiscard]] std::string Use() override;

private:
    int m_healing;
};
