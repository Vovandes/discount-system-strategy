#pragma once

class Order; // forward declaration — здесь не нужен полный класс

class DiscountStrategy {
public:
	[[nodiscard]] virtual double calculate(const Order& order) const = 0;
	virtual ~DiscountStrategy() = default;
protected:
	DiscountStrategy() = default;
};