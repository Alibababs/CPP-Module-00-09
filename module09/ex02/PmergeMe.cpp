#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{
    // std::cout << "PmergeMe constructor called" << std::endl;
}

PmergeMe::PmergeMe(const PmergeMe &copy) : _vector(copy._vector), _deque(copy._deque)
{
    std::cout << "PmergeMe copy constructor called" << std::endl;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &copy)
{
   std::cout << "PmergeMe copy assignment operator called" << std::endl;
   if (this != &copy)
   {
        _vector = copy._vector;
        _deque = copy._deque;
   }
   return *this;
}

PmergeMe::~PmergeMe()
{
    // std::cout << "PmergeMe destructor called" << std::endl;
}

static int isvalidArgument(int argc, char **argv)
{
    std::vector<long> temp_vector;

    for (int i = 1; i < argc; i++)
    {
        for (size_t j = 0; argv[i][j]; j++)
            if (!std::isdigit(argv[i][j]))
                return (1);
        long num = std::strtol(argv[i], NULL, 10);
            if (num > INT_MAX)
                return (1);
        for (size_t k = 0; k < temp_vector.size(); k++)
            if (temp_vector[k] == num)
                return (1);
        temp_vector.push_back(num);
    }
    return 0;
}

//7,8,27,100,11,46,2,53,0

template <typename Container>
static void fordJohnsonSort(Container &container) 
{
    typedef std::pair<int, int> Pair;

    if (container.size() <= 1)
        return;

    // Gestion de l'element impair 0
    bool odd = (container.size() % 2 != 0);
    int straggler = 0;
    if (odd) 
    {
        straggler = container.back();
        container.pop_back();
    }

    // Creation des paires [7, 8][27, 100][11, 46][2, 53]
    std::vector<Pair> pairs;
    for (size_t i = 0; i < container.size(); i += 2) 
    {
        int a = container[i];
        int b = container[i + 1];
        if (a < b)
            pairs.push_back(std::make_pair(b, a));
        else
            pairs.push_back(std::make_pair(a, b));
    }

    // Premier element (max) dans firsts, second dans pend [8, 100, 46, 53]
    Container firsts;
    for (size_t i = 0; i < pairs.size(); i++)
        firsts.push_back(pairs[i].first);

    fordJohnsonSort(firsts); // firsts = [8, 46, 53, 100]

    Container pend;
    for (typename Container::iterator it = firsts.begin(); it != firsts.end(); it++) 
    {
        int first_val = *it;
        for (typename std::vector<Pair>::iterator pit = pairs.begin(); pit != pairs.end(); ++pit) 
        {
            if (pit->first == first_val) 
            {
                pend.push_back(pit->second);
                pairs.erase(pit);
                break;
            }
        }
    } // pend = [7, 11, 2, 27]

    // Construction de la main_chain [7, 8, 46, 53, 100]
    Container main_chain;
    if (!pend.empty())
        main_chain.push_back(pend[0]);
    for (typename Container::iterator it = firsts.begin(); it != firsts.end(); it++)
        main_chain.push_back(*it);

    // Calcul de la sequence Jacobsthal
    size_t pend_size = pend.size();
    if (pend_size > 1) 
    {
        std::vector<size_t> jacob;
        jacob.push_back(0);
        jacob.push_back(1);

        while (1) 
        {
            size_t next = jacob[jacob.size() - 1] + 2 * jacob[jacob.size() - 2];
            if (next > pend_size - 1) 
                break;
            jacob.push_back(next);
        }
        // jacob = [0, 1, 3]
        // Construction de la sequence d'insertion
        std::vector<size_t> sequence;
        for (size_t i = 1; i < jacob.size(); i++) 
        {
            size_t start = jacob[i];
            size_t prev = jacob[i - 1];
            // Insertion selon la sequence
            for (size_t j = start; j > prev; --j) 
            {
                if (j <= pend_size - 1)
                    sequence.push_back(j);
            }
        }

        // Ajouter le reste non couverts par Jacobsthal en fin
        size_t last_jacob = jacob[jacob.size() - 1];
        for (size_t j = pend_size - 1; j > last_jacob; j--)
            sequence.push_back(j);

        // Insertion dans main_chain selon la sequence calculee
        for (size_t i = 0; i < sequence.size(); i++) 
        {
            typename Container::iterator pos = std::lower_bound(main_chain.begin(), main_chain.end(), pend[sequence[i]]);
            main_chain.insert(pos, pend[sequence[i]]);
        }
    }

    // Insertion de l'element impair
    if (odd) 
    {
        typename Container::iterator pos = std::lower_bound(main_chain.begin(), main_chain.end(), straggler);
        main_chain.insert(pos, straggler);
    }

    container = main_chain;
}

void PmergeMe::printTime(int argc, char **argv, double durationV, double durationD)
{
    std::cout << "Before: ";
    for (int i = 1; i < argc; i++)
        std::cout << argv[i] << " ";
    std::cout << std::endl;

    std::cout << "After: ";
    for (size_t i = 0; i < _vector.size(); i++)
        std::cout << _vector[i] << " ";
    std::cout << std::endl;
    
    std::cout << "Time to process a range of " << _vector.size() 
              << " elements with std::vector : " 
              << (durationV / (CLOCKS_PER_SEC)) * 1e3 << " ms" 
              << std::endl;
    
    std::cout << "Time to process a range of " << _deque.size() 
              << " elements with std::deque  : " 
              << (durationD / (CLOCKS_PER_SEC)) * 1e3 << " ms" 
              << std::endl;
}

int PmergeMe::sortAlgo(int argc, char **argv)
{
    if (isvalidArgument(argc, argv) == 1)
        return (1);
    
    std::clock_t startV = std::clock();
    for (int i = 1; i < argc; i++)
        _vector.push_back(std::atoi(argv[i]));
    fordJohnsonSort(_vector);
    std::clock_t endV = std::clock();

    std::clock_t startD = std::clock();
    for (int i = 1; i < argc; i++)
        _deque.push_back(std::atoi(argv[i]));
    fordJohnsonSort(_deque);
    std::clock_t endD = std::clock();

    double durationV = static_cast<double>(endV - startV);
    double durationD = static_cast<double>(endD - startD);
    printTime(argc, argv, durationV, durationD);

    return 0;
}
