#include "Bureaucrat.hpp"

int	main(void)
{
	try
	{
		Bureaucrat bob("Bob", 42);
		std::cout << bob << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat jim("Jim", 0);
		std::cout << jim << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat tom("Tom", 151);
		std::cout << tom << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat boss("Boss", 2);
		std::cout << boss << std::endl;
		boss.incrementGrade();
		std::cout << boss << std::endl;
		boss.incrementGrade();
		std::cout << boss << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat intern("Intern", 149);
		std::cout << intern << std::endl;
		intern.decrementGrade();
		std::cout << intern << std::endl;
		intern.decrementGrade();
		std::cout << intern << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;
	try
	{
		Bureaucrat ghost("Ghost", 200);
	}
	catch (Bureaucrat::GradeTooHighException &e)
	{
		std::cout << "Catch TooHigh : " << e.what() << std::endl;
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "Catch TooLow : " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat a("A", 10);
		Bureaucrat b(a);
		Bureaucrat c("C", 100);
		std::cout << a << std::endl;
		std::cout << b << std::endl;
		std::cout << c << std::endl;
		c = a;
		std::cout << c << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;
	Bureaucrat d;
	std::cout << d << std::endl;

	return (0);
}