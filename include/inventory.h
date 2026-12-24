#pragma once

#include "item.h"

#include <cstddef>
#include <string>
#include <vector>

class Inventory
{
public:
    [[nodiscard]] std::size_t GetSize() const;
    [[nodiscard]] Item* At(std::size_t index) const;
    [[nodiscard]] Item* Find(const std::string& name) const;

    [[nodiscard]] bool Add(Item* item);
    [[nodiscard]] bool Remove(std::size_t index);
    [[nodiscard]] std::vector<std::string> UseAll();
    void Clear();

private:
    std::vector<Item*> m_items;
};
