#pragma once

#include "item.hpp"

class Armor : public Item {
public:
    Armor(const std::string& name, int quantity, int defense)
        : Item(name, quantity), defense_(defense < 0 ? 0 : defense) {}

    int defense() const { return defense_; }

    std::string use() override {
        return "Equip: " + name_;
    }

private:
    int defense_;
};
