#include <iostream>
#include <memory>
#include "order.hpp"
#include "no_discount.hpp"
#include "percentage_discount.hpp"
#include "fixed_discount.hpp"
#include "loyalty_discount.hpp"

namespace vs {
	void demo( );
}

int main( ) {
	vs::demo( );

	return 0;
}

void vs::demo( ) {
		Order order(1001, 2500.0, "Dzhuna Kun");

		// Начальная цена без скидки
		order.set_strategy(std::make_unique<NoDiscount>( ));
		std::cout << "Price: " << order.get_final_price( ) << '\n';

		// Процентная скидка 10%
		order.set_strategy(std::make_unique<PercentageDiscount>(10));
		std::cout << "After 10%: " << order.get_final_price( ) << '\n';

		// Фиксированная 500
		order.set_strategy(std::make_unique<FixedDiscount>(500));
		std::cout << "After 500 off: " << order.get_final_price( ) << '\n';

		// Лояльность: 5% если больше 2000
		order.set_strategy(std::make_unique<LoyaltyDiscount>(2000, 5));
		std::cout << "Loyalty: " << order.get_final_price( ) << '\n';

	}
