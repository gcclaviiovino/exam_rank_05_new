#include "bigint.hpp"
#include <algorithm>


bigint::bigint()
	: digits("0")
{}

bigint::bigint(unsigned long n) {
	std::ostringstream	oss;

	oss << n;
	digits = oss.str();
}

bigint::bigint(const bigint& other)
	: digits(other.digits)
{}

bigint	&bigint::operator=(const bigint& other) {
	if (this != &other)
		digits = other.digits;
	return *this;
}

bigint::~bigint()
{}

const std::string	&bigint::getDigits() const {
	return digits;
}

bigint	bigint::operator+(const bigint& other) const {
	std::string	numDig = other.getDigits();
	int	i = digits.length() - 1;
	int	j = numDig.length() - 1;
	int	carry = 0;
	std::string	resStr = "";

	while (i >= 0 || j >= 0 || carry > 0) {
		int	d1 = (i >= 0) ? (digits[i] - '0') : 0;
		int	d2 = (j >= 0) ? (numDig[j] - '0') : 0;
		int	sum = d1 + d2 + carry;
		resStr += (sum % 10) + '0';
		carry = sum / 10;
		i--;
		j--;
	}
	std::reverse(resStr.begin(), resStr.end());
	bigint	bigRes;
	bigRes.digits = resStr;
	return bigRes;
}

bigint	&bigint::operator+=(const bigint& other) {
	*this = *this + other;
	return *this;
}

bigint	&bigint::operator++() {
	*this = *this + bigint(1);
	return *this;
}

bigint	bigint::operator++(int) {
	bigint	tmp = *this;
	operator++();
	return tmp;
}

bool	bigint::operator==(const bigint& other) const {
	return this->digits == other.getDigits();
}

bool	bigint::operator!=(const bigint& other) const {
	return !(*this == other);
}

bool	bigint::operator<(const bigint& other) const {
	if (digits.length() != other.getDigits().length())
		return digits.length() < other.getDigits().length();
	return digits < other.getDigits();
}

bool	bigint::operator>(const bigint& other) const {
	if (digits.length() != other.getDigits().length())
		return digits.length() > other.getDigits().length();
	return digits > other.getDigits();
}

bool	bigint::operator<=(const bigint& other) const {
	return (*this < other || *this == other);
}

bool	bigint::operator>=(const bigint& other) const {
	return (*this > other || *this == other);
}

bigint	&bigint::operator<<=(const bigint& amount) {
	if (digits == "0" || amount.getDigits() == "0")
		return *this;
	std::istringstream iss(amount.getDigits());
	int	n;
	iss >> n;

	for (int i = 0; i < n; i++) {
		digits.append("0");
	}
	return *this;
}

bigint	&bigint::operator>>=(const bigint& amount) {
	if (digits == "0" || amount.getDigits() == "0")
	return *this;

	std::istringstream iss(amount.getDigits());
	int	n;
	iss >> n;


	int	len = digits.length() - n;
	if (n >= (int)digits.length())
		digits = "0";
	else
		digits.resize(len);
	return *this;
}

bigint	bigint::operator<<(const bigint& amount) const {
	bigint	res = *this;
	res<<=(amount);
	return res;
}

bigint	bigint::operator>>(const bigint& amount) const {
	bigint	res = *this;
	res>>=(amount);
	return res;
}

std::ostream	&operator<<(std::ostream &os, const bigint& num) {
	os << num.getDigits();
	return os;
}