#ifndef INTERN_HPP
# define INTERN_HPP

# include "AForm.hpp"

class Intern
{
	private:

		AForm *createShrubbery(std::string const &target) const;
		AForm *createRobotomy(std::string const &target) const;
		AForm *createPardon(std::string const &target) const;

	public:

		Intern();
		Intern(Intern const &src);
		Intern &operator=(Intern const &src);
		~Intern();

		AForm *makeForm(std::string const &formName, std::string const &target) const;
};

#endif