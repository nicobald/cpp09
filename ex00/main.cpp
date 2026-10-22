#include "BitcoinExchange.hpp"

int arg_parsing(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Invalid number of arguments" << std::endl;
        return(1);
    }
    std::string input = argv[1];
    size_t pos = input.rfind(".");
    if (pos == std::string::npos || pos == 0)
    {
        std::cerr << "Wrong format arg need to be a .txt" << std::endl;
        return(1);
    }
    std::string sub = input.substr(pos);
    if (sub != ".txt")
    {
        std::cerr << "Wrong format arg need to be a .txt" << std::endl;
        return(1);
    }
    std::ifstream file(input.c_str());
    if (!file.is_open())
    {
        std::cerr << "Can't open the file or file doesn't exist" << std::endl;
        return(1);
    }
    return(0);
}

int file_parsing(char **arg)
{
    std::ifstream file(arg[1]);
    std::string line;
    std::getline(file, line);
    if (line != "date | value")
    {
        std::cerr << "first line must be date | value" << std::endl;
        return (1);
    }
    while (std::getline(file, line))
    {
        std::cout << line << std::endl;
        size_t pos = line.find(" | ");
        if (pos == std::string::npos)
        {
            std::cerr << "Error format must be date | value" << std::endl;
            return (1);
        }
        size_t pos1 = line.rfind(" | ");
        if (pos != pos1)
        {
            std::cerr << "Error format must be date | value" << std::endl;
            return (1);
        }
        std::string sub1 = line.substr(0, pos - 1);
        std::string sub2 = line.substr(pos + 3);
        std::cout << sub1 << std::endl;
        std::cout << sub2 << std::endl;
        
    }
    return (0);
}

int main(int argc, char **argv)
{
    if (arg_parsing(argc, argv) == 1 || file_parsing(argv) == 1)
        return(1);
    
//     std::string extension = substr();
//     argv[1]
}