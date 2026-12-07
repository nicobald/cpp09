#pragma once

#include <string>
#include <iostream>
#include <cctype>
#include <stack>
#include <list>

class RPN
{
    private:
        std::stack<int, std::list<int> > _stack;

    public:
        RPN();
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN();

        int calculate(std::string input);
        int do_operation(char op);
};
