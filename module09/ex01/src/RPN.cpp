#include "RPN.hpp"
#include <stack>
#include <list>
#include <sstream>
#include <cctype>

RPN::RPN() {}

RPN::RPN(const RPN &other) { (void)other; }

RPN	&RPN::operator=(const RPN &other) {
	(void)other;
	return *this;
}

RPN::~RPN() {}

long	RPN::calculate(const std::string &expr) const {
	std::stack<long, std::list<long>>	stack;
	std::istringstream					iss(expr);
	std::string							token;

	while (iss >> token)
	{
		if (token.length() != 1)
			throw InvalidExpression();

		char	c = token[0];

		if (std::isdigit(static_cast<unsigned char>(c)))
		{
			stack.push(c - '0');
			continue;
		}
		if (stack.size() < 2)
			throw InvalidExpression();

		long	b = stack.top(); stack.pop();
		long	a = stack.top(); stack.pop();

		switch ((c))
		{
		case '+':
			stack.push(a + b);
			break;
		case '-':
			stack.push(a - b);
			break;
		case '*':
			stack.push(a * b);
			break;
		case '/':
			if (b == 0)
				throw InvalidExpression();
			stack.push(a / b);
			break;
		default:
			throw InvalidExpression();
		}
	}
	if (stack.size() != 1)
		throw InvalidExpression();
	return stack.top();
}

const char *RPN::InvalidExpression::what() const throw()
{
	return "Error";
}