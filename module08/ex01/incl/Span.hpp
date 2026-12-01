#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <iterator>
#include <stdexcept>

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

		// makes it possible to fill your Span using a range of iterators. Template to make sure std::list, std::deque etc also works.
		template <typename InputIt>
		void	addRange(InputIt first, InputIt second)
		{
			if (static_cast<unsigned long>(std::distance(first, last)) > _maxSize - _numbers.size())
				throw std::length_error("Span: not enough space for range");
			_numbers.insert(_numbers.end(), first, last);
		}
};


#endif