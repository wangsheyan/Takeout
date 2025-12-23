/*
main.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 22/12/2025
Updated: 22/12/2025
*/

#include <iostream>
#include <fstream>
#include "order_processor.h"
#include "moped_rider.h"
#include "bicycle_rider.h"
#include "file_parser.h"

/**
 * Shows how to use this program.
 * @param program_name the name of the executable
 */
void print_usage(const std::string& program_name)
{
    std::cerr << "Usage: " << program_name << " <input_file>" << std::endl;
    std::cerr << "Example: " << program_name << " orders.txt" << std::endl;
}

/**
 * Sets up all the riders in the system.
 * @param processor the order processor to add riders to
 */
void setup_riders(Order_Processor& processor)
{
    processor.add_rider(new Moped_Rider("Anne", 32));
    processor.add_rider(new Moped_Rider("Jim", 28));
    processor.add_rider(new Bicycle_Rider("Sue", 4, 23));
    processor.add_rider(new Bicycle_Rider("Bill", 5, 17));
    processor.add_rider(new Moped_Rider("James", 25));
    processor.add_rider(new Moped_Rider("Amy", 24));
    processor.add_rider(new Moped_Rider("Bob", 27));
    processor.add_rider(new Bicycle_Rider("Steve", 3, 21));
}

/**
 * Main entry point, processes the input file.
 * @param argc number of command line arguments
 * @param argv array of argument strings
 * @return 0 on success, 1 on error
 */
int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        print_usage(argv[0]);
        return 1;
    }
    
    std::string input_file = argv[1];
    File_Parser parser(input_file);
    
    if (!parser.validate_file())
    {
        std::cerr << "Error: " << parser.get_error() << std::endl;
        return 1;
    }
    
    Order_Processor processor;
    setup_riders(processor);
    
    std::ifstream file(input_file);
    std::string line;
    bool is_date;
    std::string current_date = "";
    bool first_day = true;
    
    while (parser.read_line(file, line, is_date))
    {
        if (is_date)
        {
            if (!first_day)
            {
                processor.write_daily_report(current_date);
            }
            current_date = line;
            processor.start_new_day(current_date);
            first_day = false;
        }
        else
        {
            Order order(0, 0, false);
            if (parser.parse_order(line, order))
            {
                processor.process_order(order);
            }
            else
            {
                std::cerr << "Warning: " << parser.get_error() << std::endl;
            }
        }
    }
    
    if (!current_date.empty())
    {
        processor.write_daily_report(current_date);
    }
    
    file.close();
    return 0;
}
