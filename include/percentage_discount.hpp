#pragma once
#include "discount_strategy.hpp"
#include "order.hpp"
#include <stdexcept>

class PercentageDiscount : public DiscountStrategy {
public:
    explicit PercentageDiscount(double percent) : percent_{ validate(percent) } {}
    [[nodiscard]] double calculate(const Order& order) const override {
        return order.get_amount() * (1.0 - percent_ / 100.0);
    }
private:
    double percent_;
    static double validate(double percent) {
        if (percent < 0.0 || percent > 100.0) {
            throw std::invalid_argument("Percentage must be in range [0, 100]");
        }
        return percent;
    }
};