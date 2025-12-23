#ifndef _ORDER_H_
#define _ORDER_H_
/*
order.h
Author: gaodongqi <dongqigao9@gmail.com>
Created: 20/12/2025
Updated: 20/12/2025
*/

#include <string>

/**
 * Represents a single delivery order with time, distance and type.
 */
class Order
{
private:
    double time_;
    double distance_;
    bool is_priority_;

public:
    /**
     * Creates an order from parsed input data.
     * @param time when order was placed
     * @param distance how far to deliver
     * @param is_priority true for priority orders
     */
    Order(double time, double distance, bool is_priority);

    /**
     * Gets order time.
     * @return time in hours.minutes format
     */
    double get_time() const;

    /**
     * Gets delivery distance.
     * @return distance in miles
     */
    double get_distance() const;

    /**
     * Is this a priority order.
     * @return true if priority
     */
    bool is_priority() const;

    /**
     * Gets the price for this order.
     * @return 3 for priority, 2 for standard
     */
    double get_price() const;
};

#endif
