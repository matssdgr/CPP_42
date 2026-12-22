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
		return d == std::numeric_limits<double>::infinity() || d == -std::numeric_limits<double>::infinity();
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
		while (i < s.length())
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
		if (s.length() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])))
			return (CHAR);
		if (s.length() == 3 && s[0] == '\'' && s[2] == '\'')
			return (CHAR);
		if (s == "nanf" || s == "+inff" || s == "-inff" || s == "inff")
			return (FLOAT);
		if (s == "nan" || s == "+inf" || s == "-inf" || s == "inf")
			return (DOUBLE);
		if (isDecimal(s,false) && s.find('.') == std::string::npos)
			return(INT);
		if (s.length() > 1 && s[s.length() -1] == 'f' && isDecimal(s.substr(0, s.length() -1), true))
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

	std::string	formatFloating(double d)
	{
		std::ostringstream	oss;

		if (isNan(d))
			return ("nan");
		if (isInf(d))
			return (d > 0 ? "+inf" : "-inf");
		if (d == std::floor(d) && std::fabs(d) < 1e16)
			oss << std::fixed << std::setprecision(1) << d;
		else
			oss << d;
		return (oss.str());
	}

	void	printFloat(double d)
	{
		std::cout << "float: ";
		if (!isNan(d) && !isInf(d) && std::fabs(d) > std::numeric_limits<float>::max())
			std::cout << "impossible";
		else
		{
			float	f = static_cast<float>(d);
			std::cout << formatFloating(static_cast<double>(f)) << "f";
		}
		std::cout << std::endl;
	}
	
	void	printDouble(double d)
	{
		std::cout << "double: " << formatFloating(d) << std::endl;
	}

	void	printAll(double d)
	{
		printChar(d);
		printInt(d);
		printFloat(d);
		printDouble(d);
	}

	void	printImpossible()
	{
		std::cout << "char: impossible\nint: impossible\nfloat::impossible\ndouble:impossible" << std::endl;
	}
}

void	ScalarConverter::convert(std::string const &literal)
{
	e_type	type = detectType(literal);
	char	*end = NULL;

	errno = 0;
	switch (type)
	{
		case CHAR:
		{
			char	c;

			if (literal.length() == 3)
				c = literal[1];
			else
				c = literal[0];
			printAll(static_cast<double>(c));
		}
		case INT:
		{
			long	l = std::strtol(literal.c_str(), &end, 10);
			if (errno == ERANGE || l < std::numeric_limits<int>::min() || l > std::numeric_limits<int>::max())
			{
				double	d = std::strtod(literal.c_str(), &end);
				printAll(d);
			}
			else
			{
				int	i = static_cast<int>(l);
				printAll(static_cast<double>(i));
			}
			break;
		}
		case FLOAT:
		{
			std::string	body = literal.substr(0, literal.length() - 1);
			double	d = std::strtod(body.c_str(), &end);
			if ((errno == ERANGE && isInf(d)) || (!isNan(d) && !isInf(d) && std::fabs(d) > std::numeric_limits<float>::max()))
				printImpossible();
			else
			{
				float	f = static_cast<float>(d);
				printAll(static_cast<double>(f));
			}
			break;
		}
		case DOUBLE:
		{
			double	d = std::strtod(literal.c_str(), &end);
			if (errno == ERANGE && isInf(d))
				printImpossible();
			else
				printAll(d);
			break ;
		}
		default:
			std::cout << "Error: invalid literal" << std::endl;
	}
}