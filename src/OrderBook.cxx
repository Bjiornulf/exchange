#include "OrderBook.h"

#include <iostream>

static void executed(Order& passive, Order& aggressive)
{
    Quantity executionQuantity = std::min(passive.getQuantity(), aggressive.getQuantity());
    passive.setQuantity(passive.getQuantity() - executionQuantity);
    aggressive.setQuantity(aggressive.getQuantity() - executionQuantity);
    std::cout << "Executed orders Passive={" << passive << "} and aggressive={" << aggressive
              << "} for Price=" << passive.getPrice() << " and Quantity=" << executionQuantity
              << '\n';
}

template <typename SelfContainer, typename OppositContainer>
static void insert(SelfContainer& selfMap, OppositContainer& oppositMap,
                   std::unique_ptr<Order>&& order)
{
    auto comparator = oppositMap.key_comp();
    if (!oppositMap.empty())
    {
        // try to match the order
        auto mapit = oppositMap.begin();
        const auto orderPrice = order->getPrice();
        while (order->getQuantity() && mapit != oppositMap.end() &&
               !comparator(orderPrice, mapit->first)) // this way, equality works
        {
            for (auto orderIt = mapit->second.begin(); orderIt != mapit->second.end();)
            {
                executed(**orderIt, *order);
                if ((*orderIt)->getQuantity() == 0)
                {
                    orderIt = mapit->second.erase(orderIt);
                }
                if (order->getQuantity() == 0)
                {
                    break;
                }
            }
            mapit = mapit->second.empty() ? oppositMap.erase(mapit) : std::next(mapit);
        }
    }
    if (order->getQuantity() != 0)
    {
        selfMap[order->getPrice()].emplace_back(std::move(order));
    }
}

bool OrderBook::insert(std::unique_ptr<Order>&& order_)
{
    if (order_->getType() != Type::Limit || order_->getValidity() != Validity::Day)
    {
        // for now, only support Limit Day orders
        return false;
    }

    if (order_->getSide() == Side::Buy)
    {
        ::insert(m_buyOrders, m_sellOrders, std::move(order_));
    }
    else
    {
        ::insert(m_sellOrders, m_buyOrders, std::move(order_));
    }

    return true;
}

std::ostream& operator<<(std::ostream& os, const OrderBook& book)
{
    os << "Buy Orders =========\n";
    for (const auto& [price, orders]: book.m_buyOrders)
    {
        os << "\tPrice=" << price << '\n';
        for (const auto& order: orders)
        {
            os << "\t\t" << *order << '\n';
        }
    }
    os << "Sell Orders =========\n";
    for (const auto& [price, orders]: book.m_sellOrders)
    {
        os << "\tPrice=" << price << '\n';
        for (const auto& order: orders)
        {
            os << "\t\t" << *order << '\n';
        }
    }
    return os;
}
