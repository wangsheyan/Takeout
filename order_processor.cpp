/*
order_processor.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 20/12/2025
Updated: 20/12/2025
*/

#include "order_processor.h"
#include <fstream>
#include <algorithm>

/**
 * Zeros out all the counters.
 */
Daily_Stats::Daily_Stats()
    : total_deliveries(0), total_money(0.0), bicycle_deliveries(0),
      bicycle_money(0.0), moped_deliveries(0), moped_money(0.0),
      missed_orders(0), date("")
{
}

/**
 * Creates processor with empty lists.
 */
Order_Processor::Order_Processor()
{
}

/**
 * Frees all the rider objects we created.
 */
Order_Processor::~Order_Processor()
{
    for (size_t i = 0; i < riders_.size(); ++i)
    {
        delete riders_[i];
    }
}

/**
 * Puts a new rider in the system.
 */
void Order_Processor::add_rider(Delivery_Rider* rider)
{
    riders_.push_back(rider);
    queue_.push_back(rider);
}

/**
 * Looks through queue to find someone who can do this delivery.
 */
Delivery_Rider* Order_Processor::find_available_rider(const Order& order)
{
    for (size_t i = 0; i < queue_.size(); ++i)
    {
        Delivery_Rider* rider = queue_[i];
        
        if (rider->get_available_time() > order.get_time())
        {
            continue;
        }
        
        if (order.is_priority() && !rider->is_moped())
        {
            continue;
        }
        
        if (rider->can_deliver(order.get_distance(), order.is_priority()))
        {
            return rider;
        }
    }
    return nullptr;
}

/**
 * Rider goes to end of queue after finishing.
 */
void Order_Processor::move_to_back(Delivery_Rider* rider)
{
    std::vector<Delivery_Rider*>::iterator it;
    it = std::find(queue_.begin(), queue_.end(), rider);
    if (it != queue_.end())
    {
        queue_.erase(it);
        queue_.push_back(rider);
    }
}

/**
 * Tries to assign order to a rider, tracks if we miss it.
 */
void Order_Processor::process_order(const Order& order)
{
    Delivery_Rider* rider = find_available_rider(order);
    
    if (rider == nullptr)
    {
        stats_.missed_orders++;
        return;
    }
    
    rider->complete_delivery(order.get_distance(), order.get_time());
    move_to_back(rider);
    
    stats_.total_deliveries++;
    stats_.total_money += order.get_price();
    
    if (rider->is_moped())
    {
        stats_.moped_deliveries++;
        stats_.moped_money += order.get_price();
    }
    else
    {
        stats_.bicycle_deliveries++;
        stats_.bicycle_money += order.get_price();
    }
}

/**
 * Gets everyone ready for a fresh day.
 */
void Order_Processor::start_new_day(const std::string& date)
{
    stats_ = Daily_Stats();
    stats_.date = date;
    
    queue_.clear();
    for (size_t i = 0; i < riders_.size(); ++i)
    {
        riders_[i]->reset_for_new_day();
        queue_.push_back(riders_[i]);
    }
}

/**
 * Returns the current stats.
 */
Daily_Stats Order_Processor::get_stats() const
{
    return stats_;
}

/**
 * Saves daily summary to a .dat file.
 */
void Order_Processor::write_daily_report(const std::string& date)
{
    std::string filename = "";
    filename += date[0];
    filename += date[1];
    filename += date[3];
    filename += date[4];
    filename += date[6];
    filename += date[7];
    filename += date[8];
    filename += date[9];
    filename += ".dat";
    
    std::ofstream file(filename);
    if (file.is_open())
    {
        file << "Total deliveries: " << stats_.total_deliveries << "\n";
        file << "Total money: " << stats_.total_money << "\n";
        file << "Bicycle deliveries: " << stats_.bicycle_deliveries << "\n";
        file << "Bicycle money: " << stats_.bicycle_money << "\n";
        file << "Moped deliveries: " << stats_.moped_deliveries << "\n";
        file << "Moped money: " << stats_.moped_money << "\n";
        file << "Missed orders: " << stats_.missed_orders << "\n";
        file.close();
    }
}
