#include "vect2.hpp"

vect2::vect2()
	: x(0), y(0)
{}

vect2::vect2(int refX, int refY)
	: x(refX), y(refY)
{}

vect2::vect2(const vect2& other)
	: x(other.x), y(other.y)
{}

vect2	&vect2::operator=(const vect2& other) {
	if (this != &other) {
		x = other.x;
		y = other.y;
	}
	return *this;
}

vect2::~vect2()
{}

int	vect2::getX() const {
	return x;
}

int	vect2::getY() const {
	return y;
}

vect2	vect2::operator+(const vect2& other) const {
	int	resX = x + other.getX();
	int	resY = y + other.getY();

	vect2	res(resX, resY);
	return res;
}

vect2	&vect2::operator+=(const vect2& other) {
	*this = *this + other;
	return *this;
}

vect2	&vect2::operator++() {
	*this = *this + vect2(1, 1);
	return *this;
}

vect2	vect2::operator++(int) {
	vect2	tmp = *this;
	operator++();
	return tmp;
}

vect2	vect2::operator-(const vect2& other) const {
	int	resX = x - other.getX();
	int	resY = y - other.getY();

	vect2	res(resX, resY);
	return res;
}

vect2	&vect2::operator-=(const vect2& other) {
	*this = *this - other;
	return *this;
}

const vect2	vect2::operator-() const {
	return (vect2(-x, -y));
}

vect2	&vect2::operator--() {
	*this = *this - vect2(1, 1);
	return *this;
}

vect2	vect2::operator--(int) {
	vect2	tmp = *this;
	operator--();
	return tmp;
}

const vect2	vect2::operator*(int num) const {
	int	resX = x * num;
	int	resY = y * num;

	vect2	res(resX, resY);
	return res;
}

vect2	&vect2::operator*=(const int num) {
	*this = *this * num;
	return *this;
}

int	vect2::operator[](const int id) const {
	if (id == 0)
		return x;
	else
		return y;
}

int	&vect2::operator[](const int id) {
	if (id == 0)
		return x;
	else
		return y;
}

bool	vect2::operator==(const vect2& other) const {
	return (x == other.getX() && y == other.getY());
}

bool	vect2::operator!=(const vect2& other) const {
	return !(*this == other);
}

const vect2	operator*(int num, const vect2& other) {
	vect2	res = other.operator*(num);
	return res;
}

std::ostream	&operator<<(std::ostream &os, const vect2& other) {
	os << "{" << other.getX() << ", " << other.getY() << "}";
	return os;
}