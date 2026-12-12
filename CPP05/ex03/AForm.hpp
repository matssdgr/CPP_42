#ifndef AFORM_HPP
# define AFORM_HPP

# include <iostream>
# include <string>
# include <exception>

class Bureaucrat;

class AForm
{
	private:

		std::string	const	name;
		bool				isSigned;
		int const			gradeToSign;
		int const			gradeToExec;

	public:

		AForm();
		AForm(std::string const& name, int gradeToSign, int gradeToExec);
		AForm(AForm const& src);
		AForm& operator=(AForm const& src);
		virtual	~AForm();

		std::string const&	getName(void) const;
		bool				getIsSigned(void) const;
		int					getGradeToSign(void) const;
		int					getGradeToExec(void) const;

		void				beSigned(Bureaucrat const& b);
		void				execute(Bureaucrat const& executor) const;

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
		class FormNotSignedException : public std::exception
		{
			public:
				virtual const char* what() const throw();
		};

	protected:

		virtual void	executeAction(void) const = 0;
};

std::ostream&	operator<<(std::ostream& out, AForm const& f);

#endif