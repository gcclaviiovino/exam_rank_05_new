#ifndef BIGINT_HPP
# define BIGINT_HPP

# include <string>
# include <iostream>
# include <sstream>

class	bigint {
	private:
	std::string	digits;

	public:
	bigint();
	bigint(unsigned long n);
	bigint(const bigint& other);
	bigint&	operator=(const bigint& other);
	~bigint();

	const std::string	&getDigits() const;
	bigint	operator+(const bigint& other) const;
	bigint	&operator+=(const bigint& other);
	bigint	&operator++();
	bigint	operator++(int);
	bool	operator==(const bigint& other) const;
	bool	operator!=(const bigint& other) const;
	bool	operator<(const bigint& other) const;
	bool	operator>(const bigint& other) const;
	bool	operator<=(const bigint& other) const;
	bool	operator>=(const bigint& other) const;
	bigint	&operator<<=(const bigint& amount);
	bigint	&operator>>=(const bigint& amount);
	bigint	operator<<(const bigint& amount) const;
	bigint	operator>>(const bigint& amount) const;
};

std::ostream	&operator<<(std::ostream& os, const bigint& num);

#endif