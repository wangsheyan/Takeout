/*
bicycle_rider.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 19/12/2025
Updated: 19/12/2025
*/

#include "bicycle_rider.h"

/**
 * Sets up bicycle rider with name, speed and daily mile limit.
 */
Bicycle_Rider::Bicycle_Rider(const std::string& name, double speed, 
                             double max_miles)
    : Delivery_Rider(name, speed), max_daily_miles_(max_miles), miles_today_(0.0)
{
}

/**
 * Bikes cant do priority orders or long distances.
 */
bool Bicycle_Rider::can_deliver(double distance, bool is_priority) const
{
    if (is_priority)
    {
        return false;
    }
    if (distance > MAX_DELIVERY_DISTANCE)
    {
        return false;
    }
    double round_trip = distance * 2.0;
    if (miles_today_ + round_trip > max_daily_miles_)
    {
        return false;
    }
    return true;
}

/**
 * Updates available time and adds to daily miles.
 */
void Bicycle_Rider::complete_delivery(double distance, double order_time)
{
    double round_trip = distance * 2.0;
    miles_today_ += round_trip;
    
    double travel_time = round_trip / get_speed();
    double hours = static_cast<int>(travel_time);
    double minutes = (travel_time - hours) * 60.0;
    
    double order_hours = static_cast<int>(order_time);
    double order_mins = (order_time - order_hours) * 100.0;
    
    double total_mins = order_mins + minutes;
    double extra_hours = static_cast<int>(total_mins / 60.0);
    total_mins = total_mins - (extra_hours * 60.0);
    
    double new_time = order_hours + hours + extra_hours;
    new_time = new_time + (total_mins / 100.0);
    
    set_available_time(new_time);
}

/**
 * New day means fresh miles to use.
 */
void Bicycle_Rider::reset_for_new_day()
{
    Delivery_Rider::reset_for_new_day();
    miles_today_ = 0.0;
}

/**
 * Nope, this is a bicycle.
 */
bool Bicycle_Rider::is_moped() const
{
    return false;
}

/**
 * Shows how many miles rider can still do today.
 */
double Bicycle_Rider::get_remaining_miles() const
{
    return max_daily_miles_ - miles_today_;
}
