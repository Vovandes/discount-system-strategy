#pragma once
#include "discount_strategy.hpp"
#include "order.hpp"
#include <stdexcept>

class LoyaltyDiscount : public DiscountStrategy {
public:
	explicit LoyaltyDiscount(double threshold, double percent)
		: threshold_{ validate_threshold(threshold) }
		, percent_{ validate_percent(percent) } {}

	[[nodiscard]] double calculate(const Order& order) const override {
		if (order.get_amount( ) > threshold_)
			return order.get_amount( ) * (1.0 - percent_ / 100.0);
		return order.get_amount( );
	}
private:
	double threshold_;
	double percent_;

	static double validate_percent(double p) {
		if (p < 0.0 || p > 100.0) throw std::invalid_argument("Percent must be in [0, 100]");
		return p;
	}
	static double validate_threshold(double t) {
		if (t < 0.0) throw std::invalid_argument("Threshold cannot be negative");
		return t;
	}
};