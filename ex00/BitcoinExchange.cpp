#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
    _data = other._data;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        _data = other._data;
    return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
}

int BitcoinExchange::load_data(std::string filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: could not open database." << std::endl;
        return (1);
    }
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line))
    {
        size_t pos = line.find(",");
        if (pos == std::string::npos)
            continue;
        std::string date = line.substr(0, pos);
        std::string rate = line.substr(pos + 1);
        _data[date] = std::strtod(rate.c_str(), NULL);
    }
    return (0);
}

bool BitcoinExchange::is_leap_year(int year)
{
    if (year % 400 == 0)
        return (true);
    if (year % 100 == 0)
        return (false);
    if (year % 4 == 0)
        return (true);
    return (false);
}

bool BitcoinExchange::check_date(std::string date)
{
    if (date.length() != 10)
        return (false);
    if (date[4] != '-' || date[7] != '-')
        return (false);
    for (size_t i = 0; i < date.length(); i++)
    {
        if (i == 4 || i == 7)
            continue;
        if (!isdigit(date[i]))
            return (false);
    }
    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12)
        return (false);
    int max_day = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11)
        max_day = 30;
    if (month == 2)
    {
        if (is_leap_year(year))
            max_day = 29;
        else
            max_day = 28;
    }
    if (day < 1 || day > max_day)
        return (false);
    return (true);
}

bool BitcoinExchange::check_value(std::string value)
{
    size_t i = 0;
    int digit = 0;
    int dot = 0;

    if (value.empty())
        return (false);
    if (value[0] == '-')
        i = 1;
    while (i < value.length())
    {
        if (isdigit(value[i]))
            digit++;
        else if (value[i] == '.')
            dot++;
        else
            return (false);
        i++;
    }
    if (digit == 0 || dot > 1)
        return (false);
    return (true);
}

void BitcoinExchange::process_line(std::string line)
{
    size_t pos = line.find(" | ");
    if (pos == std::string::npos)
    {
        std::cerr << "Error: bad input => " << line << std::endl;
        return;
    }
    std::string date = line.substr(0, pos);
    std::string value = line.substr(pos + 3);
    if (!check_date(date) || !check_value(value))
    {
        std::cerr << "Error: bad input => " << line << std::endl;
        return;
    }
    if (value[0] == '-')
    {
        std::cerr << "Error: not a positive number." << std::endl;
        return;
    }
    double nb = std::strtod(value.c_str(), NULL);
    if (nb > 1000)
    {
        std::cerr << "Error: too large a number." << std::endl;
        return;
    }
    std::map<std::string, double>::iterator it = _data.upper_bound(date);
    if (it == _data.begin())
    {
        std::cerr << "Error: bad input => " << line << std::endl;
        return;
    }
    it--;
    std::cout << date << " => " << value << " = " << nb * it->second << std::endl;
}

int BitcoinExchange::process_file(std::string filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return (1);
    }
    std::string line;
    if (!std::getline(file, line))
        return (0);
    if (line != "date | value")
        process_line(line);
    while (std::getline(file, line))
        process_line(line);
    return (0);
}
