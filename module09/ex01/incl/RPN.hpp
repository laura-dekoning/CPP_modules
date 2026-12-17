#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <exception>

class RPN
{
public:
	RPN();
	RPN(RPN &other);
	RPN	&operator=(RPN &other);
	~RPN();

	long	calculate(const std::string &expr) const;

	class InvalidExpression : public std::exception
	{
	public:
		const char *what() const throw();
	};
};

#endif