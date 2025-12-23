#ifndef _ORDER_PROCESSOR_H_
#define _ORDER_PROCESSOR_H_
/*
order_processor.h
Author: gaodongqi <dongqigao9@gmail.com>
Created: 20/12/2025
Updated: 20/12/2025
*/

#include <vector>
#include <string>
#include "delivery_rider.h"
#include "order.h"

/**
 * Holds the stats for one day of deliveries.
 */
struct Daily_Stats
{
    int total_deliveries;
    double total_money;
    int bicycle_deliveries;
    double bicycle_money;
    int moped_deliveries;
    double moped_money;
    int missed_orders;
    std::string date;
    
    Daily_Stats();
};

/**
 * Manages the rider queue and processes orders.
 */
class Order_Processor
{
private:
    std::vector<Delivery_Rider*> riders_;
    std::vector<Delivery_Rider*> queue_;
    Daily_Stats stats_;

    /**
     * Finds a rider who can take this order.
     * @param order the order to assign
     * @return pointer to rider or nullptr if none available
     */
    Delivery_Rider* find_available_rider(const Order& order);

    /**
     * Moves rider to back of queue after delivery.
     * @param rider the rider to move
     */
    void move_to_back(Delivery_Rider* rider);

public:
    /**
     * Sets up processor with empty rider list.
     */
    Order_Processor();

    /**
     * Cleans up allocated riders.
     */
    ~Order_Processor();

    /**
     * Adds a rider to the system.
     * @param rider pointer to rider object
     */
    void add_rider(Delivery_Rider* rider);

    /**
     * Handles one order, assigns to rider or marks missed.
     * @param order the order to process
     */
    void process_order(const Order& order);

    /**
     * Resets everything for a new day.
     * @param date the new date string
     */
    void start_new_day(const std::string& date);

    /**
     * Gets current day stats for output.
     * @return the stats struct
     */
    Daily_Stats get_stats() const;

    /**
     * Writes daily summary to file.
     * @param date date string in DD/MM/YYYY format
     */
    void write_daily_report(const std::string& date);
};

#endif
