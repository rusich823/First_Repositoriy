#include "List.h"
#include <iostream>

int main() {
	int arrr[] = {1,2,3};
	LinkedList<int> list;
	LinkedList <int> ar( arrr, 3);
	std::cout << "vvedi chisl list" << std::endl;
	list.input();
	list.output();

	list.add_pos(100, 2);
	list.output();
	list.sort();
	list.output();
	auto first = list.begin();
	first++;
	first++;
	auto first1 = list.end();
	list.del_k(first, first1);
	list.output();

	list.insert(list.begin(), 6);
	list.output();
	auto a = list.find_max();
	std::cout <<a->getData();

	return 0;

}