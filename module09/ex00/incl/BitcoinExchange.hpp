#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

class BitcoinExchange
{
private:
	std::map<std::string, float>	_db;

public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	void	loadDatabase(const std::string &filename);
	void	processInput(const std::string &filename) const;

	bool	isValidDate(const std::string &date) const;
	bool	parseValue(const std::string &str, float &value) const;
	float	getRate(const std::string &date) const;
	void	processLine(const std::string &line) const;
};



#endif
