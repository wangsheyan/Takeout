/*
test_riders.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 22/12/2025
Updated: 22/12/2025
*/

#include "catch.hpp"
#include "moped_rider.h"
#include "bicycle_rider.h"

/**
 * Tests for moped rider basic stuff.
 */
TEST_CASE("Moped rider creation", "[moped]")
{
    Moped_Rider anne("Anne", 32);
    
    REQUIRE(anne.get_name() == "Anne");
    REQUIRE(anne.get_speed() == 32);
    REQUIRE(anne.is_moped() == true);
}

/**
 * Tests moped can deliver anywhere.
 */
TEST_CASE("Moped can deliver any distance", "[moped]")
{
    Moped_Rider jim("Jim", 28);
    
    REQUIRE(jim.can_deliver(1.0, false) == true);
    REQUIRE(jim.can_deliver(5.0, false) == true);
    REQUIRE(jim.can_deliver(10.0, true) == true);
}

/**
 * Tests moped delivery time calculation.
 */
TEST_CASE("Moped delivery updates time", "[moped]")
{
    Moped_Rider bob("Bob", 27);
    bob.complete_delivery(1.0, 10.00);
    
    REQUIRE(bob.get_available_time() > 10.00);
}

/**
 * Tests bicycle rider creation.
 */
TEST_CASE("Bicycle rider creation", "[bicycle]")
{
    Bicycle_Rider sue("Sue", 4, 23);
    
    REQUIRE(sue.get_name() == "Sue");
    REQUIRE(sue.get_speed() == 4);
    REQUIRE(sue.is_moped() == false);
}

/**
 * Tests bicycle distance limit.
 */
TEST_CASE("Bicycle cannot deliver over 2 miles", "[bicycle]")
{
    Bicycle_Rider bill("Bill", 5, 17);
    
    REQUIRE(bill.can_deliver(1.5, false) == true);
    REQUIRE(bill.can_deliver(2.0, false) == true);
    REQUIRE(bill.can_deliver(2.5, false) == false);
    REQUIRE(bill.can_deliver(3.0, false) == false);
}

/**
 * Tests bicycle cant do priority orders.
 */
TEST_CASE("Bicycle cannot do priority orders", "[bicycle]")
{
    Bicycle_Rider steve("Steve", 3, 21);
    
    REQUIRE(steve.can_deliver(1.0, true) == false);
    REQUIRE(steve.can_deliver(0.5, true) == false);
}

/**
 * Tests bicycle daily mileage limit.
 */
TEST_CASE("Bicycle daily mileage limit", "[bicycle]")
{
    Bicycle_Rider bill("Bill", 5, 17);
    
    bill.complete_delivery(2.0, 10.00);
    bill.complete_delivery(2.0, 11.00);
    bill.complete_delivery(2.0, 12.00);
    bill.complete_delivery(2.0, 13.00);
    
    REQUIRE(bill.can_deliver(2.0, false) == false);
}

/**
 * Tests reset for new day.
 */
TEST_CASE("Bicycle reset for new day", "[bicycle]")
{
    Bicycle_Rider sue("Sue", 4, 23);
    
    sue.complete_delivery(2.0, 10.00);
    sue.complete_delivery(2.0, 11.00);
    sue.reset_for_new_day();
    
    REQUIRE(sue.get_available_time() == 0.0);
    REQUIRE(sue.get_remaining_miles() == 23);
}
