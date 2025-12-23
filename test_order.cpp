/*
test_order.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 22/12/2025
Updated: 22/12/2025
*/

#include "catch.hpp"
#include "order.h"
#include "order_processor.h"
#include "moped_rider.h"
#include "bicycle_rider.h"

/**
 * Tests order creation.
 */
TEST_CASE("Order creation", "[order]")
{
    Order standard(10.30, 1.5, false);
    Order priority(11.45, 2.0, true);
    
    REQUIRE(standard.get_time() == 10.30);
    REQUIRE(standard.get_distance() == 1.5);
    REQUIRE(standard.is_priority() == false);
    
    REQUIRE(priority.is_priority() == true);
}

/**
 * Tests order pricing.
 */
TEST_CASE("Order pricing", "[order]")
{
    Order standard(10.00, 1.0, false);
    Order priority(10.00, 1.0, true);
    
    REQUIRE(standard.get_price() == 2.0);
    REQUIRE(priority.get_price() == 3.0);
}

/**
 * Tests processor setup.
 */
TEST_CASE("Order processor setup", "[processor]")
{
    Order_Processor processor;
    processor.add_rider(new Moped_Rider("Anne", 32));
    processor.add_rider(new Bicycle_Rider("Sue", 4, 23));
    
    processor.start_new_day("01/11/2025");
    Daily_Stats stats = processor.get_stats();
    
    REQUIRE(stats.total_deliveries == 0);
    REQUIRE(stats.missed_orders == 0);
}

/**
 * Tests processing a standard order.
 */
TEST_CASE("Process standard order", "[processor]")
{
    Order_Processor processor;
    processor.add_rider(new Moped_Rider("Anne", 32));
    processor.start_new_day("01/11/2025");
    
    Order order(10.00, 1.0, false);
    processor.process_order(order);
    
    Daily_Stats stats = processor.get_stats();
    REQUIRE(stats.total_deliveries == 1);
    REQUIRE(stats.total_money == 2.0);
    REQUIRE(stats.moped_deliveries == 1);
}

/**
 * Tests processing a priority order.
 */
TEST_CASE("Process priority order", "[processor]")
{
    Order_Processor processor;
    processor.add_rider(new Moped_Rider("Jim", 28));
    processor.start_new_day("01/11/2025");
    
    Order order(10.00, 1.5, true);
    processor.process_order(order);
    
    Daily_Stats stats = processor.get_stats();
    REQUIRE(stats.total_deliveries == 1);
    REQUIRE(stats.total_money == 3.0);
    REQUIRE(stats.moped_deliveries == 1);
}

/**
 * Tests missed order when no rider available.
 */
TEST_CASE("Missed order tracking", "[processor]")
{
    Order_Processor processor;
    processor.add_rider(new Bicycle_Rider("Sue", 4, 23));
    processor.start_new_day("01/11/2025");
    
    Order priority_order(10.00, 1.0, true);
    processor.process_order(priority_order);
    
    Daily_Stats stats = processor.get_stats();
    REQUIRE(stats.missed_orders == 1);
    REQUIRE(stats.total_deliveries == 0);
}

/**
 * Tests bicycle gets standard orders.
 */
TEST_CASE("Bicycle handles standard order", "[processor]")
{
    Order_Processor processor;
    processor.add_rider(new Bicycle_Rider("Bill", 5, 17));
    processor.start_new_day("01/11/2025");
    
    Order order(10.00, 1.5, false);
    processor.process_order(order);
    
    Daily_Stats stats = processor.get_stats();
    REQUIRE(stats.bicycle_deliveries == 1);
    REQUIRE(stats.bicycle_money == 2.0);
}
