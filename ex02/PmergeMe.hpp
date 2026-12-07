#pragma once

#include <string>
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <algorithm>
#include <vector>
#include <deque>

class PmergeMe
{
    private:
        std::vector<int> _vec;
        std::deque<int> _deq;

    public:
        PmergeMe();
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);
        ~PmergeMe();

        int check_args(int argc, char **argv);
        void run(int argc, char **argv);
        void sort_vector(std::vector<int> &v);
        void sort_deque(std::deque<int> &d);
};
