#pragma once

#include "item.h"
#include <algorithm>

#include <cstddef>
#include <string>
#include <vector>

class Inventory
{
public:
    [[nodiscard]] bool Add(Item* item)
    {
        if (item == nullptr)
        {
            return false;
        }

        if (std::find(m_items.begin(), m_items.end(), item) != m_items.end())
        {
            return false;
        }

        m_items.push_back(item);
        return true;
    }

    [[nodiscard]] std::size_t GetSize() const
    {
        return m_items.size();
    }

    [[nodiscard]] Item* At(std::size_t index) const
    {
        if (index >= m_items.size())
        {
            return nullptr;
        }

        return m_items[index];
    }

    [[nodiscard]] Item* Find(const std::string& name) const
    {
        for (Item* item : m_items)
        {
            if (item->GetName() == name)
            {
                return item;
            }
        }

        return nullptr;
    }

    [[nodiscard]] bool Remove(std::size_t index)
    {
        if (index >= m_items.size())
        {
            return false;
        }

        m_items.erase(m_items.begin() + index);
        return true;
    }

    [[nodiscard]] std::vector<std::string> UseAll()
    {
        std::vector<std::string> messages;
        for (Item* item : m_items)
        {
            messages.push_back(item->Use());
        }

        return messages;
    }

    void Clear()
    {
        m_items.clear();
    }

private:
    std::vector<Item*> m_items;
};
