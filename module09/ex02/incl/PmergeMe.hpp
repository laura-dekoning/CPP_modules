#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <cstddef>

class PmergeMe
{
private:
	size_t	_comparisons;

public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	static bool	parseNumber(const char *str, int &out);

	void	sortVector(std::vector<int> &vec);
	void	sortDeque(std::deque<int> &deq);

	size_t	getComparisons() const;
	void	resetComparisons();

private:
	bool	_less(int a, int b);

	// VECTOR //
	std::vector<size_t>	_vecMergeInsert(const std::vector<int> &values, const std::vector<size_t> &index);
	std::vector<size_t>	_vecInsertionOrder(size_t smallCount) const;
	size_t				_vecBinarySearch(const std::vector<int> &values, const std::vector<size_t> &chain, size_t end, size_t item);


	// DEQUE //
	std::deque<size_t>	_deqMergeInsert(const std::deque<int> &values, const std::deque<size_t> &index);
	std::deque<size_t>	_deqInsertionOrder(size_t smallCount) const;
	size_t				_deqBinarySearch(const std::deque<int> &values, const std::deque<size_t> &chain, size_t end, size_t item);
};



#endif