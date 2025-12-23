#ifndef _FILE_PARSER_H_
#define _FILE_PARSER_H_
/*
file_parser.h
Author: gaodongqi <dongqigao9@gmail.com>
Created: 20/12/2025
Updated: 20/12/2025
*/

#include <string>
#include <vector>
#include "order.h"

/**
 * Reads and parses the input file, checks for errors.
 */
class File_Parser
{
private:
    std::string filename_;
    std::string error_message_;
    bool has_error_;

    /**
     * Checks if a line looks like a date.
     * @param line the line to check
     * @return true if its a date
     */
    bool is_date_line(const std::string& line) const;

    /**
     * Parses order line into components.
     * @param line the order line
     * @param time output for time
     * @param distance output for distance
     * @param is_priority output for priority flag
     * @return true if parse worked
     */
    bool parse_order_line(const std::string& line, double& time,
                          double& distance, bool& is_priority);

public:
    /**
     * Creates parser for given file.
     * @param filename path to input file
     */
    File_Parser(const std::string& filename);

    /**
     * Tries to open and validate the file.
     * @return true if file is ok
     */
    bool validate_file();

    /**
     * Gets the error message if something went wrong.
     * @return error string
     */
    std::string get_error() const;

    /**
     * Gets the filename.
     * @return filename string
     */
    std::string get_filename() const;

    /**
     * Reads next line from file, tells you if its a date or order.
     * @param file the input stream
     * @param line output for the line
     * @param is_date output true if line is a date
     * @return true if read worked
     */
    bool read_line(std::ifstream& file, std::string& line, bool& is_date);

    /**
     * Parses an order line into an Order object.
     * @param line the line to parse
     * @param order output Order object
     * @return true if parse worked
     */
    bool parse_order(const std::string& line, Order& order);
};

#endif
