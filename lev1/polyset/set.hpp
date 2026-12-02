#ifndef SET_HPP
# define SET_HPP

# include "searchable_bag.hpp"

class	set {
	private:
	searchable_bag	*bag;
	set();

	public:
	set(searchable_bag& ref);
	set(const set& other);
	set	&operator=(const set& other);
	~set();

	const searchable_bag	&getBag() const;
	void insert(int);
	void insert(int *, int);
	void print() const; 
	void clear();

	bool	has(int) const;
};

#endif