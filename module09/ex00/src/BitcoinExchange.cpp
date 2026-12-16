#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db) {}

BitcoinExchange&	BitcoinExchange::operator=(const BitcoinExchange &other) {
	if (this != &other)
		_db = other._db;

	return (*this);
}

BitcoinExchange::~BitcoinExchange() {}


void	BitcoinExchange::loadDatabase(const std::string &filename) {

}

void	BitcoinExchange::processInput(const std::string &filename) const {

}


bool	BitcoinExchange::isValidDate(const std::string &date) const {

}

bool	BitcoinExchange::parseValue(const std::string &str, float &value) const {

}

float	BitcoinExchange::getRate(const std::string &date) const {

}

void	BitcoinExchange::processLine(const std::string &line) const {

}
