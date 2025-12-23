#ifndef _DELIVERY_RIDER_H_
#define _DELIVERY_RIDER_H_
/*
delivery_rider.h
Author: gaodongqi <dongqigao9@gmail.com>
Created: 18/12/2025
Updated: 18/12/2025
*/

#include <string>

/**
 * Base class for all delivery riders, handles common stuff like name and speed.
 */
class Delivery_Rider
{
private:
    std::string name_;
    double speed_;
    double available_time_;

public:
    /**
     * Creates a new rider with given name and speed.
     * @param name rider's name
     * @param speed how fast they go in mph
     */
    Delivery_Rider(const std::string& name, double speed);

    /**
     * Destructor.
     */
    virtual ~Delivery_Rider();

    /**
     * Gets the rider's name.
     * @return name string
     */
    std::string get_name() const;

    /**
     * Gets rider speed in mph.
     * @return speed value
     */
    double get_speed() const;

    /**
     * When will this rider be free again.
     * @return time in hours.minutes format
     */
    double get_available_time() const;

    /**
     * Sets when rider will be available.
     * @param time the new available time
     */
    void set_available_time(double time);

    /**
     * Checks if rider can take this delivery.
     * @param distance how far in miles
     * @param is_priority true for priority orders
     * @return true if they can do it
     */
    virtual bool can_deliver(double distance, bool is_priority) const = 0;

    /**
     * Rider finishes a delivery and updates their status.
     * @param distance how far they went
     * @param order_time when the order came in
     */
    virtual void complete_delivery(double distance, double order_time) = 0;

    /**
     * Resets rider for a new day.
     */
    virtual void reset_for_new_day();

    /**
     * Is this a moped rider or bike rider.
     * @return true if on a moped
     */
    virtual bool is_moped() const = 0;
};

#endif
