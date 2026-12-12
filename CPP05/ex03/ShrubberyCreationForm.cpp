#include "ShrubberyCreationForm.hpp"
#include <fstream>

ShrubberyCreationForm::ShrubberyCreationForm() : AForm("ShrubberyCreationForm", 145, 137), target("default")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(std::string const &target) : AForm("ShrubberyCreationForm", 145, 137), target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(ShrubberyCreationForm const &src) : AForm(src), target(src.target)
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(ShrubberyCreationForm const &src)
{
	if (this != &src)
	{
		AForm::operator=(src);
		this->target = src.target;
	}
	return (*this);
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

std::string const& ShrubberyCreationForm::getTarget(void) const
{
	return (target);
}

void	ShrubberyCreationForm::executeAction(void) const
{
	std::string		filename = target + "_shrubbery";
	std::ofstream	file(filename.c_str());

	if (!file.is_open())
		throw FileOpenException();
	file << "    *         *         *" << std::endl;
	file << "   ***       ***       ***" << std::endl;
	file << "  *****     *****     *****" << std::endl;
	file << " *******   *******   *******" << std::endl;
	file << "    |         |         |" << std::endl;
	file.close();
}

const char*	ShrubberyCreationForm::FileOpenException::what() const throw()
{
	return ("Could not open file");
}