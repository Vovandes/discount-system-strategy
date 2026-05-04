#pragma once
#include "discount_strategy.hpp"
#include "order.hpp"
#include <algorithm>
#include <stdexcept>

class FixedDiscount : public DiscountStrategy {
public:
	explicit FixedDiscount(double amount)
		: discount_amount_{ validate(amount) } {}

	[[nodiscard]] double calculate(const Order& order) const override {
		return std::max(0.0, order.get_amount( ) - discount_amount_);
	}

private:
	double discount_amount_;
	static double validate(double meaning_for_check) {
		if (meaning_for_check < 0.0) { throw std::invalid_argument("Fixed discount cannot be negative"); }
		return meaning_for_check;
	}
};