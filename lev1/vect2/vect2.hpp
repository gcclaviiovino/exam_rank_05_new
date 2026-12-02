#ifndef VECT2_HPP
# define VECT2_HPP

# include <iostream>

class	vect2 {
	private:
	int	x;
	int	y;

	public:
	vect2();
	vect2(int refX, int refY);
	vect2(const vect2& other);
	vect2	&operator=(const vect2& other);
	~vect2();

	int	getX() const;
	int	getY() const;

	vect2		operator+(const vect2& other) const;
	vect2		&operator+=(const vect2& other);
	vect2		&operator++();
	vect2		operator++(int);
	vect2		operator-(const vect2& other) const;
	const vect2	operator-() const;
	vect2		&operator-=(const vect2& other);
	vect2		&operator--();
	vect2		operator--(int);
	const vect2	operator*(int num) const;
	vect2		&operator*=(const int num);
	int			operator[](const int id) const;
	int			&operator[](const int id);
	bool		operator==(const vect2& other) const;
	bool		operator!=(const vect2& other) const;
};

std::ostream	&operator<<(std::ostream &os, const vect2& val);
const vect2		operator*(int, const vect2& other);

#endif