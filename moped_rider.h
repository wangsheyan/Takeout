#ifndef _MOPED_RIDER_H_
#define _MOPED_RIDER_H_
/*
moped_rider.h
Author: gaodongqi <dongqigao9@gmail.com>
Created: 19/12/2025
Updated: 19/12/2025
*/

#include "delivery_rider.h"

/**
 * Moped riders can deliver anywhere and handle priority orders.
 */
class Moped_Rider : public Delivery_Rider
{
public:
    /**
     * Creates a moped rider with name and speed.
     * @param name rider's name
     * @param speed how fast in mph
     */
    Moped_Rider(const std::string& name, double speed);

    /**
     * Checks if can take this order, mopeds can go anywhere.
     * @param distance how far in miles
     * @param is_priority priority flag
     * @return always true for mopeds
     */
    bool can_deliver(double distance, bool is_priority) const override;

    /**
     * Finishes delivery and calculates when rider is free again.
     * @param distance miles traveled
     * @param order_time when order was placed
     */
    void complete_delivery(double distance, double order_time) override;

    /**
     * Moped riders return true here.
     * @return true
     */
    bool is_moped() const override;
};

#endif
