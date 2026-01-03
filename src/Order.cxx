#include "Order.h"

#include <math.h>

#include <iostream>
#include <stdexcept>

uint64_t Order::nextID = 0;

std::ostream& operator<<(std::ostream& os, Side side)
{
    switch (side)
    {
        case Side::Buy:
            return os << "Buy";
        case Side::Sell:
            return os << "Sell";
    }
    return os << "Unknown";
}

std::ostream& operator<<(std::ostream& os, Validity validity)
{
    switch (validity)
    {
        case Validity::Day:
            return os << "Day";
    }
    return os << "Unknown";
}

std::ostream& operator<<(std::ostream& os, Type type)
{
    switch (type)
    {
        case Type::Limit:
            return os << "Limit";
        case Type::Market:
            return os << "Market";
    }
    return os << "Unknown";
}

Order::Order(Side side, Type type, Validity validity, Price price, Quantity quantity)
    : m_ID{nextID++},
      m_side{side},
      m_type{type},
      m_validity{validity},
      m_quantity{quantity},
      m_price{price}
{
    if (m_price == 0.0)
    {
        throw std::logic_error("Cannot create an order with 0 price");
    }

    if (m_quantity == 0)
    {
        throw std::logic_error("Cannot create an order with 0 quantity");
    }
}

std::ostream& operator<<(std::ostream& os, const Order& order)
{
    return os << "ID=" << order.m_ID << " Side=" << order.m_side << " Type=" << order.m_type
              << " Validity=" << order.m_validity << " Price=" << order.m_price
              << " Quantity=" << order.m_quantity;
}
