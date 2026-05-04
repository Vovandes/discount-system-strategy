#include "order.hpp"
#include "discount_strategy.hpp"

Order::Order(int id, double amount, std::string customer)
	: id_{ id }, amount_{ amount }, customer_{ std::move(customer) } {}

void Order::set_strategy(std::unique_ptr<DiscountStrategy> new_strategy) {
	strategy_ = std::move(new_strategy);
}

double Order::get_final_price( ) const {
	if (strategy_) {
		return strategy_->calculate(*this);
	}
	return amount_;  // fallback, если стратегии нет
}