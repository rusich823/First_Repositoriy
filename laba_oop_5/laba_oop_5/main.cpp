#include "List.h"
#include <iostream>

int main() {
	int arrr[] = {1,2,3};
	LinkedList<int> list;
	LinkedList <int> ar( arrr, 3);
	std::cout << "vvedi chisl 3" << std::endl;
	for (int i = 0; i < 3; i++) {
		int s;
		std::cin >> s;
		list.addToTail(s);
	}
	
	list.output();

	list.add_pos(100, 2);
	list.output();


	return 0;

}