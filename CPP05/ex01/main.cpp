#include "Bureaucrat.hpp"
#include "Form.hpp"

int	main(void)
{
	try
	{
		Form contract("Contract", 50, 25);
		std::cout << contract << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Form bad("Bad", 0, 25);
		std::cout << bad << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
	try
	{
		Form bad2("Bad2", 50, 151);
		std::cout << bad2 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat boss("Boss", 10);
		Form permit("Permit", 50, 25);
		std::cout << boss << std::endl;
		std::cout << permit << std::endl;
		boss.signForm(permit);
		std::cout << permit << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat intern("Intern", 140);
		Form secret("Secret", 5, 1);
		std::cout << intern << std::endl;
		std::cout << secret << std::endl;
		intern.signForm(secret);
		std::cout << secret << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat exact("Exact", 42);
		Bureaucrat almost("Almost", 43);
		Form f42("Form42", 42, 42);
		almost.signForm(f42);
		exact.signForm(f42);
		std::cout << f42 << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	std::cout << std::endl;

	try
	{
		Bureaucrat boss("Boss", 1);
		Form a("A", 10, 10);
		Form b("B", 100, 100);
		boss.signForm(a);
		Form c(a);
		std::cout << a << std::endl;
		std::cout << c << std::endl;
		std::cout << b << std::endl;
		b = a;
		std::cout << b << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	return (0);
}