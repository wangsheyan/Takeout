#ifndef _BICYCLE_RIDER_H_
#define _BICYCLE_RIDER_H_
/*
bicycle_rider.h
Author: gaodongqi <dongqigao9@gmail.com>
Created: 19/12/2025
Updated: 19/12/2025
*/

#include "delivery_rider.h"

const double MAX_DELIVERY_DISTANCE = 2.0;

/**
 * Bicycle riders have distance limits and daily mileage caps.
 */
class Bicycle_Rider : public Delivery_Rider
{
private:
    double max_daily_miles_;
    double miles_today_;

public:
    /**
     * Creates a bicycle rider with name, speed and daily limit.
     * @param name rider's name
     * @param speed how fast in mph
     * @param max_miles max miles they can cycle per day
     */
    Bicycle_Rider(const std::string& name, double speed, double max_miles);

    /**
     * Checks if can take this order, bikes have limits.
     * @param distance how far in miles
     * @param is_priority priority orders need mopeds
     * @return true if distance ok and have miles left
     */
    bool can_deliver(double distance, bool is_priority) const override;

    /**
     * Finishes delivery and updates miles used today.
     * @param distance miles traveled
     * @param order_time when order was placed
     */
    void complete_delivery(double distance, double order_time) override;

    /**
     * Resets daily miles counter for new day.
     */
    void reset_for_new_day() override;

    /**
     * Bicycle riders return false here.
     * @return false
     */
    bool is_moped() const override;

    /**
     * How many miles left today.
     * @return remaining miles
     */
    double get_remaining_miles() const;
};

#endif
