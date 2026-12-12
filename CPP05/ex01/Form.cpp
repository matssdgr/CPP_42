#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form() : name("Default"), isSigned(false), gradeToSign(150), gradeToExec(150)
{
}

Form::Form(std::string const& name, int gradeToSign, int gradeToExec) : name(name), isSigned(false), gradeToSign(gradeToSign), gradeToExec(gradeToExec)
{
	if (gradeToSign < 1 || gradeToExec < 1)
		throw GradeTooHighException();
	if (gradeToSign > 150 || gradeToExec > 150)
		throw GradeTooLowException();
} 

Form::Form(Form const& src) : name(src.name), isSigned(src.isSigned), gradeToSign(src.gradeToSign), gradeToExec(src.gradeToExec)
{
}

Form& Form::operator=(Form const& src)
{
	if (this != &src)
		this->isSigned = src.isSigned;
	return (*this);
}

Form::~Form()
{
}

std::string const& Form::getName(void) const
{
	return (name);
}

bool Form::getIsSigned(void) const
{
	return (isSigned);
}

int Form::getGradeToSign(void) const
{
	return (gradeToSign);
}

int	Form::getGradeToExec(void) const
{
	return (gradeToExec);
}

void	Form::beSigned(Bureaucrat const& b)
{
	if (gradeToSign < b.getGrade())
		throw GradeTooLowException();
	isSigned = true;
}

const char* Form::GradeTooHighException::what() const throw()
{
	return ("Grade too high");
}

const char* Form::GradeTooLowException::what() const throw()
{
	return ("Grade too low");
}

std::ostream& operator<<(std::ostream& out, Form const& f)
{
	out << "Form " << f.getName(); 
	if (f.getIsSigned() == true)
		out << "\nSigned: yes";
	else
		out << "\nSigned: no";
	out << "\nGrade to sign: " << f.getGradeToSign() << "\nGrade to execute: " << f.getGradeToExec();
	return (out);
}