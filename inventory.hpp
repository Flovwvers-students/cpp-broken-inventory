#pragma once

#include "item.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Inventory {
public:
    bool add(Item* item) {
        if (item == nullptr) {
            return false;
        }
        if (std::find(items_.begin(), items_.end(), item) != items_.end()) {
            return false;
        }
        items_.push_back(item);
        return true;
    }

    std::size_t size() const {
        return items_.size();
    }

    Item* at(std::size_t index) const {
        if (index >= items_.size()) {
            return nullptr;
        }
        return items_[index];
    }

    Item* find(const std::string& name) const {
        for (Item* item : items_) {
            if (item->name() == name) {
                return item;
            }
        }
        return nullptr;
    }

    bool remove(std::size_t index) {
        if (index >= items_.size()) {
            return false;
        }
        items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
        return true;
    }

    std::vector<std::string> useAll() {
        std::vector<std::string> messages;
        messages.reserve(items_.size());
        for (Item* item : items_) {
            messages.push_back(item->use());
        }
        return messages;
    }

    void clear() {
        items_.clear();
    }

private:
    std::vector<Item*> items_;
};
