#ifndef SHRUBBERYCREATIONFORM_HPP
# define SHRUBBERYCREATIONFORM_HPP

# include "AForm.hpp"

class ShrubberyCreationForm : public AForm
{
	private:

		std::string target;

	public:

		ShrubberyCreationForm();
		ShrubberyCreationForm(std::string const &target);
		ShrubberyCreationForm(ShrubberyCreationForm const &src);
		ShrubberyCreationForm &operator=(ShrubberyCreationForm const &src);
		virtual ~ShrubberyCreationForm();

		std::string const &getTarget(void) const;

		class FileOpenException : public std::exception
		{
			public:
			virtual const char *what() const throw();
		};

	protected:

		virtual void executeAction(void) const;
};

#endif