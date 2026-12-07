#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
    _vec = other._vec;
    _deq = other._deq;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        _vec = other._vec;
        _deq = other._deq;
    }
    return (*this);
}

PmergeMe::~PmergeMe()
{
}

int PmergeMe::check_args(int argc, char **argv)
{
    for (int i = 1; i < argc; i++)
    {
        std::string arg = argv[i];
        if (arg.empty() || arg.length() > 10)
            return (1);
        for (size_t j = 0; j < arg.length(); j++)
        {
            if (!isdigit(arg[j]))
                return (1);
        }
        if (std::atol(arg.c_str()) > 2147483647)
            return (1);
    }
    return (0);
}

void PmergeMe::sort_vector(std::vector<int> &v)
{
    if (v.size() < 2)
        return;

    std::vector<int> big;
    std::vector<int> small;
    for (size_t i = 0; i + 1 < v.size(); i += 2)
    {
        if (v[i] > v[i + 1])
        {
            big.push_back(v[i]);
            small.push_back(v[i + 1]);
        }
        else
        {
            big.push_back(v[i + 1]);
            small.push_back(v[i]);
        }
    }

    std::vector<int> chain = big;
    sort_vector(chain);

    std::vector<int> pend;
    std::vector<int> used(big.size(), 0);
    for (size_t i = 0; i < chain.size(); i++)
    {
        for (size_t j = 0; j < big.size(); j++)
        {
            if (used[j] == 0 && big[j] == chain[i])
            {
                pend.push_back(small[j]);
                used[j] = 1;
                break;
            }
        }
    }
    if (v.size() % 2 == 1)
        pend.push_back(v[v.size() - 1]);

    chain.insert(chain.begin(), pend[0]);
    size_t prev = 1;
    size_t curr = 3;
    size_t limit = 3;
    while (prev < pend.size())
    {
        size_t top = curr;
        if (top > pend.size())
            top = pend.size();
        for (size_t i = top; i > prev; i--)
        {
            size_t end = limit;
            if (end > chain.size())
                end = chain.size();
            std::vector<int>::iterator pos = std::lower_bound(chain.begin(), chain.begin() + end, pend[i - 1]);
            chain.insert(pos, pend[i - 1]);
        }
        size_t next = curr + 2 * prev;
        prev = curr;
        curr = next;
        limit = limit * 2 + 1;
    }
    v = chain;
}

void PmergeMe::sort_deque(std::deque<int> &d)
{
    if (d.size() < 2)
        return;

    std::deque<int> big;
    std::deque<int> small;
    for (size_t i = 0; i + 1 < d.size(); i += 2)
    {
        if (d[i] > d[i + 1])
        {
            big.push_back(d[i]);
            small.push_back(d[i + 1]);
        }
        else
        {
            big.push_back(d[i + 1]);
            small.push_back(d[i]);
        }
    }

    std::deque<int> chain = big;
    sort_deque(chain);

    std::deque<int> pend;
    std::deque<int> used(big.size(), 0);
    for (size_t i = 0; i < chain.size(); i++)
    {
        for (size_t j = 0; j < big.size(); j++)
        {
            if (used[j] == 0 && big[j] == chain[i])
            {
                pend.push_back(small[j]);
                used[j] = 1;
                break;
            }
        }
    }
    if (d.size() % 2 == 1)
        pend.push_back(d[d.size() - 1]);

    chain.push_front(pend[0]);
    size_t prev = 1;
    size_t curr = 3;
    size_t limit = 3;
    while (prev < pend.size())
    {
        size_t top = curr;
        if (top > pend.size())
            top = pend.size();
        for (size_t i = top; i > prev; i--)
        {
            size_t end = limit;
            if (end > chain.size())
                end = chain.size();
            std::deque<int>::iterator pos = std::lower_bound(chain.begin(), chain.begin() + end, pend[i - 1]);
            chain.insert(pos, pend[i - 1]);
        }
        size_t next = curr + 2 * prev;
        prev = curr;
        curr = next;
        limit = limit * 2 + 1;
    }
    d = chain;
}

void PmergeMe::run(int argc, char **argv)
{
    std::cout << "Before:";
    for (int i = 1; i < argc; i++)
        std::cout << " " << argv[i];
    std::cout << std::endl;

    clock_t start = clock();
    for (int i = 1; i < argc; i++)
        _vec.push_back(std::atoi(argv[i]));
    sort_vector(_vec);
    clock_t end = clock();
    double time_vec = (double)(end - start) / CLOCKS_PER_SEC * 1000000;

    start = clock();
    for (int i = 1; i < argc; i++)
        _deq.push_back(std::atoi(argv[i]));
    sort_deque(_deq);
    end = clock();
    double time_deq = (double)(end - start) / CLOCKS_PER_SEC * 1000000;

    std::cout << "After:";
    for (size_t i = 0; i < _vec.size(); i++)
        std::cout << " " << _vec[i];
    std::cout << std::endl;

    std::cout << "Time to process a range of " << _vec.size() << " elements with std::vector : " << time_vec << " us" << std::endl;
    std::cout << "Time to process a range of " << _deq.size() << " elements with std::deque : " << time_deq << " us" << std::endl;
}
