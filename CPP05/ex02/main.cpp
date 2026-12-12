#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int	main(void)
{
	Bureaucrat	boss("Boss", 1);
	Bureaucrat	middle("Middle", 50);
	Bureaucrat	intern("Intern", 150);

	std::cout << boss << std::endl << middle << std::endl << intern << std::endl;

	std::cout << std::endl;
	{
		ShrubberyCreationForm	shrub("home");
		std::cout << shrub << std::endl;
		middle.executeForm(shrub);
		intern.signForm(shrub);
		middle.signForm(shrub);
		intern.executeForm(shrub);
		middle.executeForm(shrub);
	}

	std::cout << std::endl;
	{
		RobotomyRequestForm	robot("Bender");
		middle.executeForm(robot);
		middle.signForm(robot);
		middle.executeForm(robot);
		for (int i = 0; i < 4; i++)
			boss.executeForm(robot);
	}

	std::cout << std::endl;
	{
		PresidentialPardonForm	pardon("Arthur Dent");
		boss.executeForm(pardon);
		middle.signForm(pardon);
		boss.signForm(pardon);
		middle.executeForm(pardon);
		boss.executeForm(pardon);
	}

	std::cout << std::endl;
	{
		AForm*	forms[3];

		forms[0] = new ShrubberyCreationForm("garden");
		forms[1] = new RobotomyRequestForm("Marvin");
		forms[2] = new PresidentialPardonForm("Ford Prefect");
		for (int i = 0; i < 3; i++)
		{
			boss.signForm(*forms[i]);
			boss.executeForm(*forms[i]);
		}
		for (int i = 0; i < 3; i++)
			delete forms[i];
	}

	std::cout << std::endl;
	{
		PresidentialPardonForm	a("Zaphod");
		boss.signForm(a);
		PresidentialPardonForm	b(a);
		PresidentialPardonForm	c("Trillian");
		std::cout << "b (copie de a), signe : " << (b.getIsSigned() ? "yes" : "no")
				  << ", cible : " << b.getTarget() << std::endl;
		c = a;
		std::cout << "c apres c = a, signe : " << (c.getIsSigned() ? "yes" : "no")
				  << ", cible : " << c.getTarget() << std::endl;
	}

	return (0);
}