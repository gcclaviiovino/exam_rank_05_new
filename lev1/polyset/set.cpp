#include "set.hpp"

set::set()
	: bag()
{}

set::set(searchable_bag& ref)
	: bag(&ref)
{}

set::set(const set& other)
	: bag(other.bag)
{}

set	&set::operator=(const set& other) {
	if (this != &other)
		bag = other.bag;
	return *this;
}

set::~set()
{}

const searchable_bag	&set::getBag() const {
	return *bag;
}

bool	set::has(int val) const {
	return bag->has(val);
}

void	set::insert(int num) {
	if (bag->has(num))
		return ;
	bag->insert(num);
}

void	set::insert(int *array, int size) {
	if (!array || size <= 0)
		return ;
	for (int i = 0; i < size; i++) {
		insert(array[i]);
	}
}

void	set::print() const {
	bag->print();
}

void	set::clear() {
	bag->clear();
}