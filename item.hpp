#pragma once

#include <string>

class Item {
public:
    Item(const std::string& name, int quantity)
        : name_(name), quantity_(quantity < 0 ? 0 : quantity) {}

    virtual ~Item() = default;

    const std::string& name() const { return name_; }
    int quantity() const { return quantity_; }

    void setQuantity(int value) {
        quantity_ = value < 0 ? 0 : value;
    }

    virtual std::string use() {
        return "Item: " + name_;
    }

protected:
    std::string name_;
    int quantity_;
};
