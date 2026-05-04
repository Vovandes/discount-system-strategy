#pragma once
#include "discount_strategy.hpp"
#include "order.hpp"

class NoDiscount : public DiscountStrategy {
public:
    [[nodiscard]] double calculate(const Order& order) const override {
        return order.get_amount();
    }
};