#include "RPN.hpp"

RPN::RPN()
{
}

RPN::RPN(const RPN &other)
{
    _stack = other._stack;
}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        _stack = other._stack;
    return (*this);
}

RPN::~RPN()
{
}

int RPN::do_operation(char op)
{
    if (_stack.size() < 2)
        return (1);
    int b = _stack.top();
    _stack.pop();
    int a = _stack.top();
    _stack.pop();

    if (op == '+')
        _stack.push(a + b);
    else if (op == '-')
        _stack.push(a - b);
    else if (op == '*')
        _stack.push(a * b);
    else
    {
        if (b == 0)
            return (1);
        _stack.push(a / b);
    }
    return (0);
}

int RPN::calculate(std::string input)
{
    for (size_t i = 0; i < input.length(); i++)
    {
        if (input[i] == ' ')
            continue;
        if (i + 1 < input.length() && input[i + 1] != ' ')
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }
        if (isdigit(input[i]))
            _stack.push(input[i] - '0');
        else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/')
        {
            if (do_operation(input[i]) == 1)
            {
                std::cerr << "Error" << std::endl;
                return (1);
            }
        }
        else
        {
            std::cerr << "Error" << std::endl;
            return (1);
        }
    }
    if (_stack.size() != 1)
    {
        std::cerr << "Error" << std::endl;
        return (1);
    }
    std::cout << _stack.top() << std::endl;
    return (0);
}
