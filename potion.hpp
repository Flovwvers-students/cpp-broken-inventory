#pragma once

#include "item.hpp"

class Potion : public Item {
public:
    Potion(const std::string& name, int quantity, int healing)
        : Item(name, quantity), healing_(healing < 0 ? 0 : healing) {}

    int healing() const { return healing_; }

    std::string use() override {
        if (quantity_ == 0) {
            return "Empty: " + name_;
        }
        --quantity_;
        return "Drink: " + name_;
    }

private:
    int healing_;
};
