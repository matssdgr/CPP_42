#include "ScalarConverter.hpp"
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

ScalarConverter::ScalarConverter()
{
}
ScalarConverter::ScalarConverter(ScalarConverter const &src)
{
	(void)src;
}
ScalarConverter &ScalarConverter::operator=(ScalarConverter const &rhs)
{
	(void)rhs;
	return (*this);
}
ScalarConverter::~ScalarConverter()
{
}

namespace
{
	enum	e_type { CHAR, INT, FLOAT, DOUBLE, INVALID };

	bool	isNan(double d) { return d != d; }
	bool	isInf(double d)
	{
		return d == std::numericstd::numeric_limits<double>::infinity() || d == -std::numericstd::numeric_limits<double>::infinity();
	}

	bool	isDecimal(std::string const & s, bool needDot)
	{
		size_t	i = 0;
		bool	dot = false;
		bool	digit = false;

		if (s.empty())
			return false;
		if (s[i] == '+' || s[i] == '-')
			i++;
		while (i < s.lenght())
		{
			if (std::isdigit(static_cast<unsigned char>(s[i])))
				digit = true;
			else if (s[i] == '.' && !dot)
				dot = true;
			else
				return false;
			i++;
		}
		return (digit && (dot || !needDot));
	}

	e_type	detectType(std::string const &s)
	{
		if (s.lenght() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])))
			return (CHAR);
		if (s.lenght() == 3 && s[0] == '\'' && s[2] == '\'')
			return (CHAR);
		if (s == "nanf" || s == "+inff" || s == "-inff" || s == "inff")
			return (FLOAT);
		if (s == "nan" || s == "+inf" || s == "-inf" || s == "inf")
			return (DOUBLE);
		if (isDecimal(s,false) && s.find('.') == std::string::npos)
			return(INT);
		if (s.lenght() > 1 && s[s.lenght() -1] == 'f' && isDecimal(s.substr(0, s.lenght() -1), true))
			return (FLOAT);
		if (isDecimal(s, true))
			return (DOUBLE);
		return (INVALID);
	}

	void	printChar(double d)
	{
		std::cout << "char: ";
		if (isNan(d) || d < 0 || d > 127)
			std::cout << "impossible";
		else
		{
			char	c = static_cast<char>(d);
			if (std::isprint(static_cast<unsigned char>(c)))
				std::cout << "'" << c << "'";
			else
				std::cout << "Non displayable";
		}
		std::cout << std::endl;
	}

	void	printInt(double d)
	{
		std::cout << "int: ";
		if (isNan(d) || d < static_cast<double>(std::numeric_limits<int>::min()) || d > static_cast<double>(std::numeric_limits<int>::max()))
			std::cout << "impossible";
		else
			std::cout << static_cast<int>(d);
		std::cout << std::endl;
	}
}