#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include "Intern.hpp"

int	main(void)
{
	Intern someRandomIntern;
	Bureaucrat boss("Boss", 1);
	Bureaucrat middle("Middle", 50);

	std::cout << std::endl;
	{
		AForm *rrf;

		rrf = someRandomIntern.makeForm("robotomy request", "Bender");
		if (rrf)
		{
			std::cout << *rrf << std::endl;
			boss.signForm(*rrf);
			boss.executeForm(*rrf);
			delete rrf;
		}
	}

	std::cout << std::endl;
	{
		std::string names[3] = {"shrubbery creation", "robotomy request",
			"presidential pardon"};
		std::string targets[3] = {"home", "Marvin", "Arthur Dent"};

		for (int i = 0; i < 3; i++)
		{
			AForm *form = someRandomIntern.makeForm(names[i], targets[i]);
			if (form)
			{
				boss.signForm(*form);
				boss.executeForm(*form);
				delete form;
			}
			std::cout << std::endl;
		}
	}

	std::cout << std::endl;
	{
		AForm *form = someRandomIntern.makeForm("coffee making", "Boss");
		if (form == NULL)
			std::cout << "makeForm a renvoye NULL" << std::endl;
		else
			delete form;
	}

	std::cout << std::endl;
	{
		AForm *form = someRandomIntern.makeForm("Robotomy Request", "Bender");
		if (form == NULL)
			std::cout << "makeForm a renvoye NULL" << std::endl;
		else
			delete form;
	}

	std::cout << std::endl;
	{
		AForm *form = someRandomIntern.makeForm("presidential pardon",
				"Ford Prefect");
		if (form)
		{
			middle.signForm(*form);    
			middle.executeForm(*form);
			delete form;
		}
	}

	return (0);
}