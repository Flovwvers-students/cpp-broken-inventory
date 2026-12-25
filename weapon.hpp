#pragma once

#include "item.hpp"

class Weapon : public Item {
public:
    Weapon(const std::string& name, int quantity, int damage)
        : Item(name, quantity), damage_(damage < 0 ? 0 : damage) {}

    int damage() const { return damage_; }

    std::string use() override {
        return "Attack: " + name_;
    }

private:
    int damage_;
};
