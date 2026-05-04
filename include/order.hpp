#pragma once
#include <memory>
#include <string>

class DiscountStrategy;

class Order {
public:
    Order(int id, double amount, std::string customer);
    void set_strategy(std::unique_ptr<DiscountStrategy> new_strategy);
    [[nodiscard]] double get_final_price( ) const;
    [[nodiscard]] double get_amount( ) const { return amount_; }
    [[nodiscard]] int get_id( ) const { return id_; }
    [[nodiscard]] const std::string& get_customer( ) const { return customer_; }
private:
    int id_;
    double amount_;
    std::string customer_;
    std::unique_ptr<DiscountStrategy> strategy_;
};