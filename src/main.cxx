#include <iostream>
#include <memory>
#include "OrderBook.h"
#include "Order.h"

int main()
{
    OrderBook ob;
    ob.insert(std::make_unique<Order>(Side::Buy, Type::Limit, Validity::Day, Price{10.0}, Quantity{10}));
    ob.insert(std::make_unique<Order>(Side::Sell, Type::Limit, Validity::Day, Price{10.0}, Quantity{5}));
    ob.insert(std::make_unique<Order>(Side::Sell, Type::Limit, Validity::Day, Price{10.0}, Quantity{10}));
    ob.insert(std::make_unique<Order>(Side::Sell, Type::Limit, Validity::Day, Price{12.0}, Quantity{10}));
    ob.insert(std::make_unique<Order>(Side::Buy, Type::Limit, Validity::Day, Price{8.0}, Quantity{10}));
    ob.insert(std::make_unique<Order>(Side::Buy, Type::Limit, Validity::Day, Price{6.0}, Quantity{10}));

    std::cout << ob << std::endl;
}
