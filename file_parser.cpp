/*
file_parser.cpp
Author: gaodongqi <dongqigao9@gmail.com>
Created: 20/12/2025
Updated: 20/12/2025
*/

#include "file_parser.h"
#include <fstream>
#include <sstream>

/**
 * Sets up parser with filename.
 */
File_Parser::File_Parser(const std::string& filename)
    : filename_(filename), error_message_(""), has_error_(false)
{
}

/**
 * Checks if this line is a date by looking for slashes.
 */
bool File_Parser::is_date_line(const std::string& line) const
{
    if (line.length() < 10)
    {
        return false;
    }
    if (line[2] == '/' && line[5] == '/')
    {
        return true;
    }
    return false;
}

/**
 * Splits order line by colons and extracts the bits.
 */
bool File_Parser::parse_order_line(const std::string& line, double& time,
                                   double& distance, bool& is_priority)
{
    size_t first_colon = line.find(':');
    size_t second_colon = line.find(':', first_colon + 1);
    
    if (first_colon == std::string::npos || second_colon == std::string::npos)
    {
        error_message_ = "Bad order format, missing colons: " + line;
        return false;
    }
    
    std::string time_str = line.substr(0, first_colon);
    std::string dist_str = line.substr(first_colon + 1, 
                                       second_colon - first_colon - 1);
    std::string type_str = line.substr(second_colon + 1);
    
    size_t dot_pos = time_str.find('.');
    if (dot_pos == std::string::npos)
    {
        error_message_ = "Bad time format: " + time_str;
        return false;
    }
    
    std::string hours_str = time_str.substr(0, dot_pos);
    std::string mins_str = time_str.substr(dot_pos + 1);
    
    int hours = 0;
    int mins = 0;
    std::stringstream ss1(hours_str);
    ss1 >> hours;
    std::stringstream ss2(mins_str);
    ss2 >> mins;
    
    time = hours + (mins / 100.0);
    
    std::stringstream ss3(dist_str);
    ss3 >> distance;
    
    if (distance <= 0)
    {
        error_message_ = "Distance must be positive: " + dist_str;
        return false;
    }
    
    if (type_str == "Priority")
    {
        is_priority = true;
    }
    else if (type_str == "Standard")
    {
        is_priority = false;
    }
    else
    {
        error_message_ = "Unknown order type: " + type_str;
        return false;
    }
    
    return true;
}

/**
 * Makes sure we can open and read the file.
 */
bool File_Parser::validate_file()
{
    std::ifstream file(filename_);
    if (!file.is_open())
    {
        error_message_ = "Cannot open file: " + filename_;
        has_error_ = true;
        return false;
    }
    file.close();
    return true;
}

/**
 * Returns what went wrong.
 */
std::string File_Parser::get_error() const
{
    return error_message_;
}

/**
 * Returns the filename we are working with.
 */
std::string File_Parser::get_filename() const
{
    return filename_;
}

/**
 * Reads one line and figures out if its a date.
 */
bool File_Parser::read_line(std::ifstream& file, std::string& line, 
                            bool& is_date)
{
    if (!std::getline(file, line))
    {
        return false;
    }
    
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
    {
        line.pop_back();
    }
    
    if (line.empty())
    {
        return false;
    }
    
    is_date = is_date_line(line);
    return true;
}

/**
 * Turns a text line into an Order object.
 */
bool File_Parser::parse_order(const std::string& line, Order& order)
{
    double time = 0;
    double distance = 0;
    bool is_priority = false;
    
    if (!parse_order_line(line, time, distance, is_priority))
    {
        return false;
    }
    
    order = Order(time, distance, is_priority);
    return true;
}
