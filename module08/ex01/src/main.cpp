#include "Span.hpp"
#include <iostream>

#define CYAN	"\033[1;36m"
#define RESET	"\033[0m"

// Helper functions to print //
static void	printSpans(Span const& sp)
{
	if (sp.getNumbers().size() <= 20)
		std::cout << "  numbers " << sp << std::endl;
	else
		std::cout << "  numbers (" << sp.getNumbers().size() << "/" << sp.getMaxSize()
				  << "): too many to print" << std::endl;
	try
	{
		unsigned int	shortest = sp.shortestSpan();
		std::cout << "  shortestSpan: " << shortest << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "  shortestSpan: exception: " << e.what() << std::endl;
	}
	try
	{
		unsigned int	longest = sp.longestSpan();
		std::cout << "  longestSpan:  " << longest << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "  longestSpan:  exception: " << e.what() << std::endl;
	}
}

static void	testSubject(void)
{
	std::cout << std::endl << CYAN "**** Subject example (expect 2 and 14) ****" RESET << std::endl;
	Span	sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << "  numbers " << sp << std::endl;
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;
}

static void	testNotEnoughNumbers(void)
{
	std::cout << std::endl << CYAN "**** Not enough numbers (expect exceptions) ****" RESET << std::endl;
	Span	empty(5);
	std::cout << "  0 numbers:" << std::endl;
	printSpans(empty);

	Span	one(5);
	one.addNumber(42);
	std::cout << "  1 number:" << std::endl;
	printSpans(one);
}

static void	testFull(void)
{
	std::cout << std::endl << CYAN "**** Span is full (expect exception on 4th number) ****" RESET << std::endl;
	Span	sp(3);
	try
	{
		sp.addNumber(1);
		sp.addNumber(2);
		sp.addNumber(3);
		std::cout << "  added 3 numbers: " << sp << std::endl;
		sp.addNumber(4);
		std::cout << "  ERROR: no exception thrown" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "  exception: " << e.what() << std::endl;
	}

	std::cout << std::endl << CYAN "**** Span(0) and default constructor (expect exceptions) ****" RESET << std::endl;
	Span	zero(0);
	try
	{
		zero.addNumber(1);
		std::cout << "  ERROR: no exception thrown" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "  Span(0): exception: " << e.what() << std::endl;
	}
	Span	def;
	try
	{
		def.addNumber(1);
		std::cout << "  ERROR: no exception thrown" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "  Span():  exception: " << e.what() << std::endl;
	}
}

static void	testSpecialValues(void)
{
	std::cout << std::endl << CYAN "**** Two numbers ****" RESET << std::endl;
	Span	two(2);
	two.addNumber(10);
	two.addNumber(4);
	printSpans(two);		// expect 6 and 6

	std::cout << std::endl << CYAN "**** Duplicates (expect shortest 0) ****" RESET << std::endl;
	Span	dup(4);
	dup.addNumber(7);
	dup.addNumber(20);
	dup.addNumber(4);
	dup.addNumber(7);
	printSpans(dup);		// expect 0 and 16

	std::cout << std::endl << CYAN "**** Negative numbers ****" RESET << std::endl;
	Span	neg(4);
	neg.addNumber(-5);
	neg.addNumber(-2);
	neg.addNumber(10);
	neg.addNumber(-20);
	printSpans(neg);		// expect 3 and 30

	std::cout << std::endl << CYAN "**** INT_MIN / INT_MAX (overflow check) ****" RESET << std::endl;
	Span	limits(2);
	limits.addNumber(INT_MIN);
	limits.addNumber(INT_MAX);
	printSpans(limits);		// expect 4294967295 and 4294967295

	Span	limits2(3);
	limits2.addNumber(INT_MIN);
	limits2.addNumber(0);
	limits2.addNumber(INT_MAX);
	printSpans(limits2);	// expect 2147483647 and 4294967295
}

static void	testAddRange(void)
{
	std::cout << std::endl << CYAN "**** AddRange with std::vector ****" RESET << std::endl;
	std::vector<int>	vec;
	vec.push_back(1);
	vec.push_back(50);
	vec.push_back(100);
	Span	spVec(10);
	spVec.addRange(vec.begin(), vec.end());
	printSpans(spVec);		// expect 49 and 99

	std::cout << std::endl << CYAN "**** AddRange with std::list ****" RESET << std::endl;
	std::list<int>	lst;
	lst.push_back(-5);
	lst.push_back(-2);
	lst.push_back(10);
	Span	spLst(10);
	spLst.addRange(lst.begin(), lst.end());
	printSpans(spLst);		// expect 3 and 15

	std::cout << std::endl << CYAN "**** AddRange with std::deque ****" RESET << std::endl;
	std::deque<int>	deq;
	deq.push_back(100);
	deq.push_back(110);
	deq.push_front(0);
	Span	spDeq(3);
	spDeq.addRange(deq.begin(), deq.end());
	printSpans(spDeq);		// expect 10 and 110

	std::cout << std::endl << CYAN "**** AddRange with a plain array ****" RESET << std::endl;
	int		arr[] = {8, 1, 42, 13};
	Span	spArr(4);
	spArr.addRange(arr, arr + 4);
	printSpans(spArr);		// expect 5 and 41

	std::cout << std::endl << CYAN "**** AddRange with part of a vector (first 3 of 0 10 20 30 40) ****" RESET << std::endl;
	std::vector<int>	part;
	for (int i = 0; i < 5; i++)
		part.push_back(i * 10);
	Span	spPart(3);
	spPart.addRange(part.begin(), part.begin() + 3);
	printSpans(spPart);		// expect 10 and 20

	std::cout << std::endl << CYAN "**** AddRange mixed with addNumber ****" RESET << std::endl;
	Span	mixed(5);
	mixed.addNumber(1000);
	mixed.addRange(arr, arr + 4);
	printSpans(mixed);		// expect 5 and 999

	std::cout << std::endl << CYAN "**** AddRange too big (expect exception, span unchanged) ****" RESET << std::endl;
	Span	small(3);
	small.addNumber(1);
	try
	{
		small.addRange(arr, arr + 4);
		std::cout << "  ERROR: no exception thrown" << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "  exception: " << e.what() << std::endl;
	}
	small.addRange(arr, arr + 2);	// 2 more still fits
	std::cout << "  added 2 numbers afterwards: ok" << std::endl;
	printSpans(small);		// numbers 1 8 1 -> expect 0 and 7

	std::cout << std::endl << CYAN "**** AddRange with empty range ****" RESET << std::endl;
	std::vector<int>	none;
	Span	spNone(1);
	spNone.addRange(none.begin(), none.end());
	std::cout << "  empty range added: ok" << std::endl;
}

static void	testCopy(void)
{
	std::cout << std::endl << CYAN "**** Copy constructor and assignment (deep copy) ****" RESET << std::endl;
	Span	original(5);
	original.addNumber(1);
	original.addNumber(10);

	Span	copy(original);
	Span	assigned(1);
	assigned = original;

	original.addNumber(11);	// only change the original
	std::cout << "  original (1 10 11):" << std::endl;
	printSpans(original);	// expect 1 and 10
	std::cout << "  copy (1 10):" << std::endl;
	printSpans(copy);		// expect 9 and 9
	std::cout << "  assigned (1 10):" << std::endl;
	printSpans(assigned);	// expect 9 and 9

	copy.addNumber(12);		// copy still has room for 3 more
	assigned.addNumber(12);	// assigned took maxSize 5 from original
	std::cout << "  copy and assigned can still add numbers: ok" << std::endl;
}

static void	testBig(void)
{
	std::cout << std::endl << CYAN "**** Big span: 20000 spread-out numbers via addRange ****" RESET << std::endl;
	std::vector<int>	numbers;
	for (int i = 0; i < 20000; i++)
		numbers.push_back((i * 7919) % 100003);	// spread out, no rand() needed
	Span	big(20000);
	big.addRange(numbers.begin(), numbers.end());
	printSpans(big);

	std::cout << std::endl << CYAN "**** Big span: 15000 numbers via addNumber (i * 3) ****" RESET << std::endl;
	Span	big2(15000);
	for (int i = 0; i < 15000; i++)
		big2.addNumber(i * 3);
	printSpans(big2);		// expect 3 and 44997
}

int	main(void)
{
	testSubject();
	testNotEnoughNumbers();
	testFull();
	testSpecialValues();
	testAddRange();
	testCopy();
	testBig();
	std::cout << std::endl;
	return (0);
}