#include "easyfind.hpp"

template <typename T>
static void printContainer(T const& container)
{
	std::cout << "\n---Container content---\n" << std::endl;
	for (typename T::const_iterator it = container.begin(); it != container.end(); ++ it)
	std::cout << "[" << std::distance(container.begin(), it) << "]\t=\t" << *it << std::endl;
}

template <typename T>
static void testEasyFind(T& container, int value)
{
	try
	{
		typename T::iterator	it = easyfind(container, value);
		std::cout << "\nFind: " << value << "\tfound at index [" << std::distance(container.begin(), it) << "] value = " << *it << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "\nFind: " << value << "\texception " << e.what() << std::endl;
	}
}


static void testVector(void)
{
	std::cout << "\n\n===== Vector =====" << std::endl;
	std::vector<int>	vec;
	for (int i = 0; i < 10; i++)
		vec.push_back(i * 10);
	printContainer(vec);
	testEasyFind(vec, 0);
	testEasyFind(vec, 90);
	testEasyFind(vec, 50);
	testEasyFind(vec, -5);

	std::vector<int>	empty;
	printContainer(empty);
	testEasyFind(empty, 42);
}

static void testList(void)
{
	std::cout << "\n\n===== List =====" << std::endl;
	std::list<int>		lst;
	lst.push_back(4);
	lst.push_back(62);
	lst.push_front(1);
	lst.push_back(-8);
	lst.push_back(120);
	printContainer(lst);
	testEasyFind(lst, 62);
	testEasyFind(lst, -8);
	testEasyFind(lst, 2);
	testEasyFind(lst, 1);
}

static void testDeque(void)
{
	std::cout << "\n\n===== Deque =====" << std::endl;
	std::deque<int>		deq;
	deq.push_back(4);
	deq.push_back(62);
	deq.push_front(1);
	deq.push_back(-8);
	deq.push_back(120);
	printContainer(deq);
	testEasyFind(deq, 62);
	testEasyFind(deq, -8);
	testEasyFind(deq, 2);
	testEasyFind(deq, 1);
}

static void testDuplicates(void)
{
	std::cout << "\n\n===== Duplicates =====" << std::endl;

	std::list<int>		lst;
	lst.push_back(4);
	lst.push_back(62);
	lst.push_front(4);
	lst.push_back(-8);
	lst.push_back(4);
	printContainer(lst);
	testEasyFind(lst, 62);
	testEasyFind(lst, -8);
	testEasyFind(lst, 2);
	testEasyFind(lst, 4);
}

int	main(void)
{
	testVector();
	testList();
	testDeque();
	testDuplicates();

	return 0;
}