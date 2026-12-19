#include "PmergeMe.hpp"
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cctype>

/* ============ Orthodox Canonical Form ============ */

PmergeMe::PmergeMe() : _comparisons(0) {}

PmergeMe::PmergeMe(const PmergeMe &other) : _comparisons(other._comparisons) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if (this != &other)
		_comparisons = other._comparisons;
	
	return (*this);
}

PmergeMe::~PmergeMe() {}

/* ===================== Input ===================== */

bool	PmergeMe::parseNumber(const char *str, int &out) {
	if (str == NULL || *str == '\0')
		return (false);
	for (size_t i = 0; str[i]; i++)
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			return (false);
	}
	errno = 0;
	long	value = std::strtol(str, NULL, 10);
	if (errno == ERANGE || value > INT_MAX || value <= 0)
		return (false);

	out = static_cast<int>(value);
	return (true);
}

/* ==================== Sorting ==================== */

void	PmergeMe::sortVector(std::vector<int> &vec) {
	std::vector<size_t>	index(vec.size());

	for (size_t i = 0; i < vec.size(); i++)
		index[i] = i;

	std::vector<size_t>	sorted = _vecMergeInsert(vec, index);
	std::vector<int>	result;

	result.reserve(vec.size());
	for (size_t i = 0; i < sorted.size(); i++)
		result.push_back(vec[sorted[i]]);
	vec = result;
}

void	PmergeMe::sortDeque(std::deque<int> &deq) {
	std::deque<size_t>	index(deq.size());

	for (size_t i = 0; i < deq.size(); i++)
		index[i] = i;

	std::deque<size_t>	sorted = _deqMergeInsert(deq, index);
	std::deque<int>	result;

	for (size_t i = 0; i < sorted.size(); i++)
		result.push_back(deq[sorted[i]]);
	deq = result;
}

/* ================== Comparisons ================== */

size_t	PmergeMe::getComparisons() const {
	return (_comparisons);
}

void	PmergeMe::resetComparisons() {
	_comparisons = 0;
}

bool	PmergeMe::_less(int a, int b) {
	++_comparisons;
	return (a < b);
}


/* ==================== Vector ==================== */

std::vector<size_t>	PmergeMe::_vecMergeInsert(const std::vector<int> &values, const std::vector<size_t> &index) {
	size_t	n = index.size();

	if (n == 0)
		return (std::vector<size_t>());
	if (n == 1)
		return (std::vector<size_t>(1, index[0]));

	// 1. making pairs
	size_t				pairCount = n / 2;
	std::vector<size_t>	bigs;
	std::vector<size_t>	partnerOf(values.size());

	for (size_t i = 0; i < pairCount; i++)
	{
		size_t	x = index[2 * i];
		size_t	y = index[2 * i + 1];

		if (_less(values[y], values[x]))
		{
			bigs.push_back(x);
			partnerOf[x] = y;
		}
		else
		{
			bigs.push_back(y);
			partnerOf[y] = x;
		}
	}

	// 2. sorting bigs recursively
	std::vector<size_t>	sortedBigs = _vecMergeInsert(values, bigs);

	// 3. finding small partners
	std::vector<size_t>	smalls;

	for (size_t i = 0; i < pairCount; i++)
		smalls.push_back(partnerOf[sortedBigs[i]]);
	if (n % 2 == 1)
		smalls.push_back(index[n - 1]);

	// 4. main chain
	std::vector<size_t>	chain;

	chain.push_back(smalls[0]);
	chain.insert(chain.end(), sortedBigs.begin(), sortedBigs.end());

	// posA[i] = current position of a_(i+1)
	std::vector<size_t>	posA(pairCount);

	for (size_t i = 0; i < pairCount; i++)
		posA[i] = i + 1;

	// 5. binary insertion with Jacobsthal
	std::vector<size_t>	order = _vecInsertionOrder(smalls.size());

	for (size_t i = 0; i < order.size(); i++)
	{
		size_t	k = order[i];
		size_t	end = (k < pairCount) ? posA[k] : chain.size();
		size_t	pos = _vecBinarySearch(values, chain, end, smalls[k]);

		chain.insert(chain.begin() + pos, smalls[k]);
		for (size_t j = 0; j < pairCount; j++)
		{
			if (posA[j] >= pos)
				++posA[j];
		}
	}
	return (chain);
}

// Jacobsthal: J(n) = J(n-1) + 2 * J(n-2), met J(0) = 0 en J(1) = 1
// Reeks: 0, 1, 1, 3, 5, 11, 21, 43, 85, ...
// Groepen: b3 b2 | b5 b4 | b11 .. b6 | b21 .. b12 | ...
std::vector<size_t>	PmergeMe::_vecInsertionOrder(size_t smallCount) const {
	std::vector<size_t>	insertOrder;
	size_t				lastDone = 1;
	size_t				jacobPrev = 1;
	size_t				jacobCur = 3;
	size_t				jacobNext;

	while (lastDone < smallCount)
	{
		size_t	top = (jacobCur < smallCount) ? jacobCur : smallCount;

		for (size_t b = top; b > lastDone; --b)
			insertOrder.push_back(b - 1);
		lastDone = jacobCur;

		jacobNext = jacobCur + 2 * jacobPrev;
		jacobPrev = jacobCur;
		jacobCur = jacobNext;
	}
	return (insertOrder);
}

size_t	PmergeMe::_vecBinarySearch(const std::vector<int> &values, const std::vector<size_t> &chain, size_t end, size_t item) {
	size_t	low = 0;
	size_t	high = end;

	while (low < high)
	{
		size_t	mid = low + (high - low) / 2;

		if (_less(values[item], values[chain[mid]]))
			high = mid;
		else
			low = mid + 1;
	}
	return (low);
}


/* ===================== Deque ===================== */

std::deque<size_t>	PmergeMe::_deqMergeInsert(const std::deque<int> &values, const std::deque<size_t> &index) {
	size_t	n = index.size();

	if (n == 0)
		return (std::deque<size_t>());
	if (n == 1)
		return (std::deque<size_t>(1, index[0]));

	// 1. making pairs
	size_t				pairCount = n / 2;
	std::deque<size_t>	bigs;
	std::deque<size_t>	partnerOf(values.size());

	for (size_t i = 0; i < pairCount; i++)
	{
		size_t	x = index[2 * i];
		size_t	y = index[2 * i + 1];

		if (_less(values[y], values[x]))
		{
			bigs.push_back(x);
			partnerOf[x] = y;
		}
		else
		{
			bigs.push_back(y);
			partnerOf[y] = x;
		}
	}

	// 2. sorting bigs recursively
	std::deque<size_t>	sortedBigs = _deqMergeInsert(values, bigs);

	// 3. finding small partners
	std::deque<size_t>	smalls;

	for (size_t i = 0; i < pairCount; i++)
		smalls.push_back(partnerOf[sortedBigs[i]]);
	if (n % 2 == 1)
		smalls.push_back(index[n - 1]);

	// 4. main chain
	std::deque<size_t>	chain;

	chain.push_back(smalls[0]);
	chain.insert(chain.end(), sortedBigs.begin(), sortedBigs.end());

	// posA[i] = current position of a_(i+1)
	std::deque<size_t>	posA(pairCount);

	for (size_t i = 0; i < pairCount; i++)
		posA[i] = i + 1;

	// 5. binary insertion with Jacobsthal
	std::deque<size_t>	order = _deqInsertionOrder(smalls.size());

	for (size_t i = 0; i < order.size(); i++)
	{
		size_t	k = order[i];
		size_t	end = (k < pairCount) ? posA[k] : chain.size();
		size_t	pos = _deqBinarySearch(values, chain, end, smalls[k]);

		chain.insert(chain.begin() + pos, smalls[k]);
		for (size_t j = 0; j < pairCount; j++)
		{
			if (posA[j] >= pos)
				++posA[j];
		}
	}
	return (chain);
}

std::deque<size_t>	PmergeMe::_deqInsertionOrder(size_t smallCount) const {
	std::deque<size_t>	insertOrder;
	size_t				lastDone = 1;
	size_t				jacobPrev = 1;
	size_t				jacobCur = 3;
	size_t				jacobNext;

	while (lastDone < smallCount)
	{
		size_t	top = (jacobCur < smallCount) ? jacobCur : smallCount;

		for (size_t b = top; b > lastDone; --b)
			insertOrder.push_back(b - 1);
		lastDone = jacobCur;

		jacobNext = jacobCur + 2 * jacobPrev;
		jacobPrev = jacobCur;
		jacobCur = jacobNext;
	}
	return (insertOrder);
}

size_t	PmergeMe::_deqBinarySearch(const std::deque<int> &values, const std::deque<size_t> &chain, size_t end, size_t item) {
	size_t	low = 0;
	size_t	high = end;

	while (low < high)
	{
		size_t	mid = low + (high - low) / 2;

		if (_less(values[item], values[chain[mid]]))
			high = mid;
		else
			low = mid + 1;
	}
	return (low);
}
