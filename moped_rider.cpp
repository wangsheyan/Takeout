/*
moped_rider.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 19/12/2025
Updated: 19/12/2025
*/

#include "moped_rider.h"

/**
 * Sets up moped rider with name and speed.
 */
Moped_Rider::Moped_Rider(const std::string& name, double speed)
    : Delivery_Rider(name, speed)
{
}

/**
 * Mopeds can deliver anywhere, no distance limit.
 */
bool Moped_Rider::can_deliver(double distance, bool is_priority) const
{
    (void)distance;
    (void)is_priority;
    return get_available_time() <= 24.0;
}

/**
 * Updates available time after finishing a delivery.
 */
void Moped_Rider::complete_delivery(double distance, double order_time)
{
    double travel_time = (2.0 * distance) / get_speed();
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
 * Yes this is a moped.
 */
bool Moped_Rider::is_moped() const
{
    return true;
}
