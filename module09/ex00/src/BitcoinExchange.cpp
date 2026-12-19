#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db) {}

BitcoinExchange&	BitcoinExchange::operator=(const BitcoinExchange &other) {
	if (this != &other)
		_db = other._db;

	return (*this);
}

BitcoinExchange::~BitcoinExchange() {}

bool	BitcoinExchange::isValidDate(const std::string &date) const {
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (size_t i = 0; i< date.length(); i++)
	{
		if (i == 4 || i == 7)
			continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return false;

	int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	if (leap)
		daysInMonth[1] = 29;

	return day <= daysInMonth[month - 1];
}

void	BitcoinExchange::loadDatabase(const std::string &filename) {
	std::ifstream	file(filename.c_str());
	std::string		line;

	if (!file.is_open())
		throw std::runtime_error("Error: could not open database.");

	if (!std::getline(file, line) || line != "date,exchange_rate")
		throw std::runtime_error("Error: invalid database header.");
	while (std::getline(file, line))
	{
		size_t	comma = line.find(",");
		if (comma == std::string::npos)
			throw std::runtime_error("Error: invalid database line => " + line);

		std::string	date = line.substr(0, comma);
		std::string	rateStr = line.substr(comma + 1);
		char		*end;
		double		rate = std::strtod(rateStr.c_str(), &end);

		if (!isValidDate(date) || rateStr.empty() || *end != '\0' || rate < 0)
			throw std::runtime_error("Error: invalid database line => " + line);

		_db[date] = static_cast<float>(rate);
	}
	if (_db.empty())
		throw std::runtime_error("Error: database is empty.");
}

void	BitcoinExchange::processInput(const std::string &filename) const {
	std::ifstream file(filename.c_str());
	std::string line;

	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	if (!std::getline(file, line) || line != "date | value")
		throw std::runtime_error("Error: invalid database header.");
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;

		size_t delimiter = line.find(" | ");
		if (delimiter == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string	date = line.substr(0, delimiter);
		std::string valueStr = line.substr(delimiter + 3);

		if (!isValidDate(date))
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		char	*end;
		double	value = std::strtod(valueStr.c_str(), &end);

		if (valueStr.empty() || *end != '\0' || value != value) // Alle vergelijking met NaN onwaar
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (value < 0)
		{
			std::cerr << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000)
		{
			std::cerr << "Error: too large a number." << std::endl;
			continue;
		}

		float	rate = getRate(date);
		if (rate < 0)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}
		std::cout << date << " => " << valueStr << " = " << value * rate << std::endl;
	}
}

float	BitcoinExchange::getRate(const std::string &date) const {
	std::map<std::string, float>::const_iterator	it = _db.lower_bound(date);

	if (it != _db.end() && it->first == date)
		return it->second;
	if (it == _db.begin())
		return -1;
	--it;
	return it->second;
}
