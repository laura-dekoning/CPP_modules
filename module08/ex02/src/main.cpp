#include <iostream>
#include <sstream>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include "MutantStack.hpp"

#define GREEN	"\033[1;32m"
#define RED		"\033[1;31m"
#define ORANGE	"\033[1;35m"
#define RESET	"\033[0m"

// Helper functions to print //
template <typename T, typename C>
static void	printStack(MutantStack<T, C> const& mstack)
{
	std::cout << " bottom -> top [";
	for (typename MutantStack<T, C>::const_iterator it = mstack.begin(); it != mstack.end(); it++)
		std::cout << *it << " ";
	std::cout << "] (size )" << mstack.size() << ")" << std::endl;
}

template <typename T>
static void	check(std::string const& label, T const& actual, std::string const& expected)
{
	std::ostringstream	oss;
	oss << actual;

	std::cout << "  " << label << ": " << oss.str() << "\t(expected: " << expected << ")"
			  << (oss.str() == expected ? GREEN "  OK" RESET : RED "  KO" RESET) << std::endl;
}

template <typename T, typename C>
static void	check(std::string const& label, MutantStack<T, C> const& actual, std::string const& expected)
{
	std::ostringstream	oss;
	oss << "[ ";
	for (typename MutantStack<T, C>::const_iterator it = actual.begin(); it != actual.end(); ++it)
		oss << *it << " ";
	oss << "] (size " << actual.size() << ")";

	std::cout << "  " << label << ":\t" << oss.str() << std::endl
			  << "  expected:\t" << expected
			  << (oss.str() == expected ? GREEN "  OK" RESET : RED "  KO" RESET) << std::endl;
}


// Subject tests //
static void	subjectWithMutantStack()
{
	std::cout << ORANGE "**** Subject test with MutantStack ****" RESET << std::endl;
	std::cout << "  expected: 17 1 5 3 5 737 0" << std::endl;

	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
}

static void	subjectWithList()
{
	std::cout << ORANGE "**** Subject test with std::list ****" RESET << std::endl;
	std::cout << "  expected: 17 1 5 3 5 737 0" << std::endl;

	std::list<int> lst;
	lst.push_back(5);
	lst.push_back(17);
	std::cout << lst.back() << std::endl;
	lst.pop_back();
	std::cout << lst.size() << std::endl;
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	lst.push_back(0);
	std::list<int>::iterator it = lst.begin();
	std::list<int>::iterator ite = lst.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
}

static void	testStackFunctions()
{
	std::cout << ORANGE "**** Test for inherited stack functions (push, pop, top, size, empty) ****" RESET << std::endl;

	MutantStack<int> mstack;
	check("emtpy", mstack.empty() ? "yes" : "no", "yes");
	check("size", mstack.size(), "0");

	for (int i = 1; i <= 5; i++)
		mstack.push(i * 10);
	check("after 5x push", mstack, "[ 10 20 30 40 50 ] (size 5)");
	check("top", mstack.top(), "50");

	mstack.pop();
	mstack.pop();
	check("after 2x pop", mstack, "[ 10 20 30 ] (size 3)");
	check("top", mstack.top(), "30");

	mstack.top() = 99;
	check("after top() = 99", mstack, "[ 10 20 99 ] (size 3)");
	check("empty", mstack.empty() ? "yes" : "no", "no");
}

static void	testEmpty()
{
	std::cout << ORANGE "**** Test for empty stack ****" RESET << std::endl;

	MutantStack<int> mstack;
	check("begin() == end()", mstack.begin() == mstack.end() ? "yes" : "no", "yes");
	check("rbegin() == rend()", mstack.rbegin() == mstack.rend() ? "yes" : "no", "yes");
	check("stack", mstack, "[ ] (size 0)");
}

static void	testIterators()
{
	std::cout << ORANGE "**** Test for iterators ****" RESET << std::endl;

	MutantStack<int> mstack;
	for (int i = 1; i <= 5; i++)
		mstack.push(i);
	check("stack", mstack, "[ 1 2 3 4 5 ] (size 5)");

	MutantStack<int>::iterator	it = mstack.begin();
	check("*begin()", *it, "1");
	++it;
	++it;
	check("after ++ ++", *it, "3");
	--it;
	check("after --", *it, "2");
	it = mstack.end();
	--it;
	check("*(--end())", *it, "5");
	check("top", mstack.top(), "5");

	for (MutantStack<int>::iterator i = mstack.begin(); i != mstack.end(); ++i)
		*i *= 10;
	check("after *it *= 10", mstack, "[ 10 20 30 40 50 ] (size 5)");
}

static void	testReverse()
{
	std::cout << ORANGE "**** Test for reverse_iterator ****" RESET << std::endl;

	MutantStack<int> mstack;
	for (int i = 1; i <= 5; i++)
		mstack.push(i);

	std::ostringstream	oss;
	for (MutantStack<int>::reverse_iterator it = mstack.rbegin(); it != mstack.rend(); ++it)
		oss << *it << " ";
	check("top -> bottom", oss.str(), "5 4 3 2 1 ");

	*mstack.rbegin() = 42;
	check("after *rbegin() = 42, top", mstack.top(), "42");
}

static void	testConst()
{
	std::cout << ORANGE "**** Test for const_iterator and const_reverse_iterator ****" RESET << std::endl;

	MutantStack<int> mstack;
	mstack.push(1);
	mstack.push(2);
	mstack.push(3);

	MutantStack<int> const&	cms = mstack;

	std::ostringstream	forward;
	for (MutantStack<int>::const_iterator it = cms.begin(); it != cms.end(); ++it)
		forward << *it << " ";
	check("const_iterator", forward.str(), "1 2 3 ");

	std::ostringstream	backward;
	for (MutantStack<int>::const_reverse_iterator it = cms.rbegin(); it != cms.rend(); ++it)
		backward << *it << " ";
	check("const_reverse_iterator", backward.str(), "3 2 1 ");

	check("top of const stack", cms.top(), "3");
	// *cms.begin() = 5;	// would not compile: const_iterator is read-only
}

static void	testCopy()
{
	std::cout << ORANGE "**** Test for Copy constructor and deep copy ****" RESET << std::endl;

	MutantStack<int> original;
	original.push(1);
	original.push(2);
	original.push(3);

	MutantStack<int>	copy(original);
	MutantStack<int>	assigned;
	assigned.push(100);
	assigned = original;

	original.push(4);
	*original.begin() = -1;

	check("original", original, "[ -1 2 3 4 ] (size 4)");
	check("copy", copy, "[ 1 2 3 ] (size 3)");
	check("assigned", assigned, "[ 1 2 3 ] (size 3)");

	MutantStack<int>&	self = assigned;	// via a reference, so clang's -Wself-assign doesn't complain
	assigned = self;
	check("self-assigned", assigned, "[ 1 2 3 ] (size 3)");
}

static void	testIsAStack()
{
	std::cout << ORANGE "**** Test to see if actually is stack ****" RESET << std::endl;

	MutantStack<int> mstack;
	mstack.push(7);
	mstack.push(8);
	mstack.push(9);

	std::stack<int>		s(mstack);
	std::ostringstream	popped;
	while (!s.empty())
	{
		popped << s.top() << " ";
		s.pop();
	}
	check("std::stack copy, popping", popped.str(), "9 8 7 ");

	std::stack<int>&	ref = mstack;
	ref.push(10);
	check("pushed 10 via std::stack&", mstack, "[ 7 8 9 10 ] (size 4)");

	MutantStack<int>	other(mstack);
	check("mstack == copy", mstack == other ? "yes" : "no", "yes");
	other.pop();
	check("after pop on copy, mstack == copy", mstack == other ? "yes" : "no", "no");
}

static void	testOtherContainers()
{
	std::cout << ORANGE "**** Test for other containers ****" RESET << std::endl;

	MutantStack<int, std::vector<int> > vecStack;
	MutantStack<int, std::list<int> > lstStack;
	for (int i = 1; i <= 4; i++)
	{
		vecStack.push(i);
		lstStack.push(i * 100);
	}
	check("std::vector", vecStack, "[ 1 2 3 4 ] (size 4)");
	check("std::list", lstStack, "[ 100 200 300 400 ] (size 4)");
}

static void	testStrings()
{
	std::cout << ORANGE "**** Test for MutantStack<std::string> ****" RESET << std::endl;

	MutantStack<std::string> mstack;
	mstack.push("onder");
	mstack.push("midden");
	mstack.push("boven");
	check("stack", mstack, "[ onder midden boven ] (size 3)");
	check("top", mstack.top(), "boven");
}

static void	testAlgorithms()
{
	std::cout << ORANGE "**** Test algorithms ****" RESET << std::endl;

	MutantStack<int> mstack;
	mstack.push(42);
	mstack.push(7);
	mstack.push(19);
	mstack.push(7);
	mstack.push(3);
	check("stack", mstack, "[ 42 7 19 7 3 ] (size 5)");

	MutantStack<int>::iterator	found = std::find(mstack.begin(), mstack.end(), 19);
	check("std::find 19", found != mstack.end() ? "found" : "not found", "found");
	check("std::count 7", std::count(mstack.begin(), mstack.end(), 7), "2");
	check("std::max_element", *std::max_element(mstack.begin(), mstack.end()), "42");

	std::sort(mstack.begin(), mstack.end());
	check("after std::sort", mstack, "[ 3 7 7 19 42 ] (size 5)");
	check("top", mstack.top(), "42");
}

static void	testBig()
{
	std::cout << ORANGE "**** Test with big stack ****" RESET << std::endl;

	MutantStack<int> mstack;
	for (int i = 0; i < 100000; i++)
		mstack.push(i);

	long	sum = 0;
	int		count = 0;
	for (MutantStack<int>::iterator it = mstack.begin(); it != mstack.end(); ++it)
	{
		sum += *it;
		count++;
	}
	check("elements", count, "100000");
	check("sum", sum, "4999950000");
	check("top", mstack.top(), "99999");
	check("*begin()", *mstack.begin(), "0");
}

int main()
{
	subjectWithMutantStack();
	std::cout << std::endl;
	subjectWithList();
	std::cout << std::endl;
	testStackFunctions();
	std::cout << std::endl;
	testEmpty();
	std::cout << std::endl;
	testIterators();
	std::cout << std::endl;
	testReverse();
	std::cout << std::endl;
	testConst();
	std::cout << std::endl;
	testCopy();
	std::cout << std::endl;
	testIsAStack();
	std::cout << std::endl;
	testOtherContainers();
	std::cout << std::endl;
	testStrings();
	std::cout << std::endl;
	testAlgorithms();
	std::cout << std::endl;
	testBig();
	std::cout << std::endl;
	return 0;
}