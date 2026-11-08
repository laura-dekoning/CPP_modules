#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <iterator>
#include "easyfind.hpp"

template <typename T>
static void printContainer(T const& container)
{
	std::cout << "---Container content---" << std::endl;
	for (typename T::const_iterator it = container.begin(); it != container.end(); ++ it)
	std::cout << "[" << it << "]\t=\t" << *it << std::endl;
}

int	main(void)
{
	std::cout << "===== Vector =====" << std::endl;
	std::vector<int>	v;
	for (int i = 0; i < 10; i++)
		v.push_back(i * 10);
	printContainer(v);


	std::cout << "===== List =====" << std::endl;
	std::list<int>		l;
	l.push_back(4);
	l.push_back(62);
	l.push_front(1);
	l.push_back(-8);
	l.push_back(120);

	
	
	std::cout << "===== Deque =====" << std::endl;
	std::deque<int>		d;
	d.push_back(4);
	d.push_back(62);
	d.push_front(1);
	d.push_back(-8);
	d.push_back(120);


	return;
}