#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm() : name("Default"), isSigned(false), gradeToSign(150), gradeToExec(150)
{
}

AForm::AForm(std::string const& name, int gradeToSign, int gradeToExec) : name(name), isSigned(false), gradeToSign(gradeToSign), gradeToExec(gradeToExec)
{
	if (gradeToSign < 1 || gradeToExec < 1)
		throw GradeTooHighException();
	if (gradeToSign > 150 || gradeToExec > 150)
		throw GradeTooLowException();
} 

AForm::AForm(AForm const& src) : name(src.name), isSigned(src.isSigned), gradeToSign(src.gradeToSign), gradeToExec(src.gradeToExec)
{
}

AForm& AForm::operator=(AForm const& src)
{
	if (this != &src)
		this->isSigned = src.isSigned;
	return (*this);
}

AForm::~AForm()
{
}

std::string const& AForm::getName(void) const
{
	return (name);
}

bool AForm::getIsSigned(void) const
{
	return (isSigned);
}

int AForm::getGradeToSign(void) const
{
	return (gradeToSign);
}

int	AForm::getGradeToExec(void) const
{
	return (gradeToExec);
}

void	AForm::beSigned(Bureaucrat const& b)
{
	if (gradeToSign < b.getGrade())
		throw GradeTooLowException();
	isSigned = true;
}

const char* AForm::GradeTooHighException::what() const throw()
{
	return ("Grade too high");
}

const char* AForm::GradeTooLowException::what() const throw()
{
	return ("Grade too low");
}

std::ostream& operator<<(std::ostream& out, AForm const& f)
{
	out << "Form " << f.getName(); 
	if (f.getIsSigned() == true)
		out << "\nSigned: yes";
	else
		out << "\nSigned: no";
	out << "\nGrade to sign: " << f.getGradeToSign() << "\nGrade to execute: " << f.getGradeToExec();
	return (out);
}

void	AForm::execute(Bureaucrat const& executor) const
{
	if (!isSigned)
		throw FormNotSignedException();
	if (executor.getGrade() > gradeToExec)
		throw GradeTooLowException();
	executeAction();
}

const char* AForm::FormNotSignedException::what() const throw()
{
	return ("Form is not signed");
}