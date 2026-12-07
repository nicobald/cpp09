#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>
#include <map>

class BitcoinExchange
{
    private:
        std::map<std::string, double> _data;

    public:
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        int load_data(std::string filename);
        int process_file(std::string filename);
        void process_line(std::string line);
        bool check_date(std::string date);
        bool check_value(std::string value);
        bool is_leap_year(int year);
};
