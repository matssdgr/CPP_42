#ifndef FORM_HPP
# define FORM_HPP

# include <iostream>
# include <string>
# include <exception>

class Bureaucrat;

class Form
{
	private:

		std::string	const	name;
		bool				isSigned;
		int const			gradeToSign;
		int const			gradeToExec;

	public:

		Form();
		Form(std::string const& name, int gradeToSign, int gradeToExec);
		Form(Form const& src);
		Form& operator=(Form const& src);
		~Form();

		std::string const&	getName(void) const;
		bool				getIsSigned(void) const;
		int					getGradeToSign(void) const;
		int					getGradeToExec(void) const;

		void				beSigned(Bureaucrat const& b);

		class GradeTooHighException : public std::exception
		{
			public:
				virtual const char* what() const throw();
		};
		class GradeTooLowException : public std::exception
		{
			public:
				virtual const char* what() const throw();
		};
};

std::ostream&	operator<<(std::ostream& out, Form const& f);

#endif