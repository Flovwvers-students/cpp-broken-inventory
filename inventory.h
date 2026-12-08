#pragma once

#include "item.h"

#include <cstddef>
#include <string>
#include <vector>

class Inventory
{
public:
    bool Add(Item* item)
    {
        if (item == nullptr)
        {
            return false;
        }

        for (Item* existing : m_items)
        {
            if (existing == item)
            {
                return false;
            }
        }

        m_items.push_back(item);
        return true;
    }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_items.size();
    }

    [[nodiscard]] Item* At(std::size_t index) const noexcept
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

    bool Remove(std::size_t index)
    {
        if (index >= m_items.size())
        {
            return false;
        }

        for (std::size_t i = index; i + 1 < m_items.size(); ++i)
        {
            m_items[i] = m_items[i + 1];
        }

        m_items.pop_back();
        return true;
    }

    std::vector<std::string> UseAll()
    {
        std::vector<std::string> messages;
        for (Item* item : m_items)
        {
            messages.push_back(item->Use());
        }

        return messages;
    }

    void Clear() noexcept
    {
        m_items.clear();
    }

private:
    std::vector<Item*> m_items;
};
