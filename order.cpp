/*
order.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 20/12/2025
Updated: 20/12/2025
*/

#include "order.h"

const double PRIORITY_PRICE = 3.0;
const double STANDARD_PRICE = 2.0;

/**
 * Sets up an order with all its details.
 */
Order::Order(double time, double distance, bool is_priority)
    : time_(time), distance_(distance), is_priority_(is_priority)
{
}

/**
 * Returns when this order came in.
 */
double Order::get_time() const
{
    return time_;
}

/**
 * Returns how far the delivery needs to go.
 */
double Order::get_distance() const
{
    return distance_;
}

/**
 * Tells you if customer paid extra for priority.
 */
bool Order::is_priority() const
{
    return is_priority_;
}

/**
 * Priority costs 3 quid, standard is 2.
 */
double Order::get_price() const
{
    if (is_priority_)
    {
        return PRIORITY_PRICE;
    }
    return STANDARD_PRICE;
}
