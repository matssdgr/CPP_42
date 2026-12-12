#include "Intern.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

Intern::Intern()
{
}

Intern::Intern(Intern const &src)
{
	(void)src;
}

Intern &Intern::operator=(Intern const &src)
{
	(void)src;
	return (*this);
}

Intern::~Intern()
{
}

AForm*	Intern::createShrubbery(std::string const& target) const
{
	return (new ShrubberyCreationForm(target));
}

AForm* Intern::createRobotomy(std::string const& target) const
{
	return (new RobotomyRequestForm(target));
}

AForm* Intern::createPardon(std::string const& target) const
{
	return (new PresidentialPardonForm(target));
}

AForm*	Intern::makeForm(std::string const& formName, std::string const& target) const
{
	std::string const	names[3] = {
		"shrubbery creation",
		"robotomy request",
		"presidential pardon"
	};
	AForm* (Intern::*creators[3])(std::string const&) const = {
		&Intern::createShrubbery,
		&Intern::createRobotomy,
		&Intern::createPardon
	};

	for (int i = 0; i < 3; i++)
	{
		if (formName == names[i])
		{
			std::cout << "Intern creates " << formName << std::endl;
			return ((this->*creators[i])(target));
		}
	}
	std::cout << "Intern couldn't create " << formName << ": this form doesn't exist" << std::endl;
	return (NULL);
}