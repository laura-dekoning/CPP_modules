#include "BitcoinExchange.hpp"
#include <iostream>
#include <exception>

int	main(int argc, char **argv)
{
	if (argc != 2) {
		std::cerr << "Usage: " << argv[0] << " <input.csv>" << std::endl;
		return (1);
	}

	BitcoinExchange	btc;
	try {
		btc.loadDatabase("data.csv");
		btc.processInput(argv[1]);
	}
	catch (std::exception const &e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return (1);
	}

	return (0);
}