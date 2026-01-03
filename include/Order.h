#pragma once

#include <cstdint>
#include <iostream>
#include <iosfwd>

enum class Side
{
    Buy,
    Sell,
};

std::ostream& operator<<(std::ostream&, Side);

enum class Type
{
    Limit,
    Market
};

std::ostream& operator<<(std::ostream&, Type);

enum class Validity
{
    Day,
};

std::ostream& operator<<(std::ostream&, Validity);

using Price = double;
using Quantity = uint64_t;

class Order
{
public:
    Order(Side, Type, Validity, Price price, Quantity quantity);

    uint64_t getID() const { return m_ID; }
    Type getType() const { return m_type; }
    Validity getValidity() const { return m_validity; }
    Side getSide() const { return m_side; }
    Quantity getQuantity() const { return m_quantity; }
    Price getPrice() const { return m_price; }

    void setType(Type type) { m_type = type; }
    void setValidity(Validity validity) { m_validity = validity; }
    void setSide(Side side) { m_side = side; }
    void setQuantity(Quantity quantity) { m_quantity = quantity; }
    void setPrice(Price price) { m_price = price; }

    friend std::ostream& operator<<(std::ostream&, const Order&);

private:
    static uint64_t nextID;

    uint64_t m_ID;
    Side m_side;
    Type m_type;
    Validity m_validity;
    Quantity m_quantity;
    Price m_price;
};
