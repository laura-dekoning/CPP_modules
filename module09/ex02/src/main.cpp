#include "PmergeMe.hpp"
#include <iostream>
#include <iomanip>
#include <ctime>

static double	elapsedTime(std::clock_t start, std::clock_t end) {
	return (static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC);
}

int	main(int argc, char **argv) {
	if (argc < 2)
	{
		std::cerr << "Error: no input given." << std::endl;
		return (1);
	}

	int		number;
	bool	hasError = false;

	for (int i = 1; i < argc; i++)
	{
		if (!PmergeMe::parseNumber(argv[i], number))
		{
			std::cerr << "Error: invalid argument => " << argv[i] << std::endl;
			hasError = true;
		}
	}
	if (hasError == true)
		return (1);

	PmergeMe			sorter;
	std::vector<int>	vec;
	std::deque<int>		deq;

	std::clock_t	vecStart = std::clock();

	for (int i = 1; i < argc; i++)
	{
		PmergeMe::parseNumber(argv[i], number);
		vec.push_back(number);
	}
	sorter.sortVector(vec);

	std::clock_t	vecEnd = std::clock();

	std::clock_t	deqStart = std::clock();

	for (int i = 1; i < argc; i++)
	{
		PmergeMe::parseNumber(argv[i], number);
		deq.push_back(number);
	}
	sorter.sortDeque(deq);

	std::clock_t	deqEnd = std::clock();

	std::cout << "Before:";
	for (int i = 1; i < argc; i++)
		std::cout << " " << argv[i];
	std::cout << std::endl;

	std::cout << "After: ";
	for (size_t i = 0; i < vec.size(); i++)
		std::cout << " " << vec[i];
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << vec.size() << " elements with std::vector : " << elapsedTime(vecStart, vecEnd) << " us" << std::endl;
	std::cout << "Time to process a range of " << deq.size() << " elements with std::deque : " << elapsedTime(deqStart, deqEnd) << " us" << std::endl;

	return (0);
}