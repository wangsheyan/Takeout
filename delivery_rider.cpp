/*
delivery_rider.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 18/12/2025
Updated: 18/12/2025
*/

#include "delivery_rider.h"

/**
 * Creates a rider with name and speed, starts with zero available time.
 */
Delivery_Rider::Delivery_Rider(const std::string& name, double speed)
    : name_(name), speed_(speed), available_time_(0.0)
{
}

/**
 * Destructor
 */
Delivery_Rider::~Delivery_Rider()
{
}

/**
 * Returns the rider's name.
 */
std::string Delivery_Rider::get_name() const
{
    return name_;
}

/**
 * Returns how fast this rider moves in mph.
 */
double Delivery_Rider::get_speed() const
{
    return speed_;
}

/**
 * Returns when this rider will be free for the next job.
 */
double Delivery_Rider::get_available_time() const
{
    return available_time_;
}

/**
 * Updates the time when rider will be available again.
 */
void Delivery_Rider::set_available_time(double time)
{
    available_time_ = time;
}

/**
 * Resets rider status for a fresh new day.
 */
void Delivery_Rider::reset_for_new_day()
{
    available_time_ = 0.0;
}
