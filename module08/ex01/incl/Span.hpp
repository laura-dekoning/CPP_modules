#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <list>
#include <deque>
#include <iterator>
#include <stdexcept>
#include <ostream>
#include <algorithm>
#include <climits>
#include <numeric>

class Span
{
	private:
		unsigned int		_maxSize;
		std::vector<int>	_numbers;

	public:
		Span(void);
		Span(unsigned int n);
		Span(Span const& other);
		Span& operator=(Span const& other);
		~Span(void);

		void			addNumber(int n);
		unsigned int	shortestSpan(void) const;
		unsigned int	longestSpan(void) const;

		std::vector<int> const&	getNumbers(void) const;
		unsigned int			getMaxSize(void) const; 

		// makes it possible to fill your Span using a range of iterators. Template to make sure std::list, std::deque etc also works.
		template <typename InputIt>
		void	addRange(InputIt first, InputIt second)
		{
			if (static_cast<unsigned long>(std::distance(first, second)) > _maxSize - _numbers.size())
				throw std::length_error("Span: not enough space for range");
			_numbers.insert(_numbers.end(), first, second);
		}
};

std::ostream&	operator<<(std::ostream& os, Span const& sp);

#endif