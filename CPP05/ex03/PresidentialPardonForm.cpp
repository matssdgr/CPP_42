#include "PresidentialPardonForm.hpp"

PresidentialPardonForm::PresidentialPardonForm() : AForm("PresidentialPardonForm", 25, 5), target("default")
{
}

PresidentialPardonForm::PresidentialPardonForm(std::string const &target) : AForm("PresidentialPardonForm", 25, 5), target(target)
{
}

PresidentialPardonForm::PresidentialPardonForm(PresidentialPardonForm const &src) : AForm(src), target(src.target)
{
}

PresidentialPardonForm &PresidentialPardonForm::operator=(PresidentialPardonForm const &src)
{
	if (this != &src)
	{
		AForm::operator=(src);
		this->target = src.target;
	}
	return (*this);
}

PresidentialPardonForm::~PresidentialPardonForm()
{
}

std::string const& PresidentialPardonForm::getTarget(void) const
{
	return (target);
}

void	PresidentialPardonForm::executeAction(void) const
{
	std::cout << target << " has been pardoned by Zaphod Beeblebrox." << std::endl;
}