#include "Span.hpp"

Span::Span(void) : _maxSize(0) {}

Span::Span(unsigned int n) : _maxSize(n)
{
	_numbers.reserve(n);
}

Span::Span(Span const& other) : _maxSize(other._maxSize), _numbers(other._numbers) {}

Span&	Span::operator=(Span const& other)
{
	if (this != &other)
	{
		_maxSize = other._maxSize;
		_numbers = other._numbers;
	}
	return (*this);
}

Span::~Span(void) {}

void	Span::addNumber(int n)
{
	if (_numbers.size() >= _maxSize)
		throw std::length_error("Span: is full");
	_numbers.push_back(n);
}

unsigned int	Span::shortestSpan(void) const
{
	if (_numbers.size() < 2)
		throw std::logic_error("Span: not enough numbers to find span");

	std::vector<long>	sorted(_numbers.begin(), _numbers.end());
	std::sort(sorted.begin(), sorted.end());

	std::vector<long>	diffs(sorted.size());
	std::adjacent_difference(sorted.begin(), sorted.end(), diffs.begin());

	// diffs[0] is just a copy of sorted[0], so skip it
	return (static_cast<unsigned int>(*std::min_element(diffs.begin() + 1, diffs.end())));
}

unsigned int	Span::longestSpan(void) const
{
	if (_numbers.size() < 2)
		throw std::logic_error("Span: not enough numbers to find span");

	long	max = *std::max_element(_numbers.begin(), _numbers.end());
	long	min = *std::min_element(_numbers.begin(), _numbers.end());

	return (static_cast<unsigned int>(max - min));
}

std::vector<int> const&	Span::getNumbers(void) const
{
	return (_numbers);
}

unsigned int			Span::getMaxSize(void) const
{
	return (_maxSize);
}

std::ostream&	operator<<(std::ostream& os, Span const& sp)
{
	std::vector<int> const&	numbers = sp.getNumbers();

	os << "(" << numbers.size() << "/" << sp.getMaxSize() << "): [ ";
	for (std::vector<int>::const_iterator it = numbers.begin(); it != numbers.end(); ++it)
		os << *it << " ";
	os << "]";
	return (os);
}