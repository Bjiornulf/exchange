#pragma once

#include <map>
#include <memory>
#include <vector>

#include "Order.h"

class OrderBook
{
public:
    bool insert(std::unique_ptr<Order>&&);

    friend std::ostream& operator<<(std::ostream&, const OrderBook&);

private:
    std::map<Price, std::vector<std::unique_ptr<Order>>, std::greater<>> m_buyOrders;
    std::map<Price, std::vector<std::unique_ptr<Order>>, std::less<>> m_sellOrders;
};
