#include "BitcoinExchange.hpp"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Error: could not open file." << std::endl;
        return (1);
    }
    BitcoinExchange btc;
    std::cout.precision(10);
    if (btc.load_data("data.csv") == 1)
        return (1);
    if (btc.process_file(argv[1]) == 1)
        return (1);
    return (0);
}
