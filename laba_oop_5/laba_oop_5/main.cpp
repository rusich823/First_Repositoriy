#include "List.h"
#include <iostream>


int main() {
	int arrr[] = {1,2,5,1 ,2 ,3 ,4 ,7 ,8 ,9 ,10};
	LinkedList <int> list( arrr,11 );
	std::cout << "vvedi chisl list" << std::endl;
	list.output();
	std::cout << (list.find_max())->getData()<< std::endl;
	list.revers();
	list.output();
	std::cout << list.getSublist(2,5)<< std::endl;
	std::cout << list.getSublist_zn(1, 5);
	list.remove_between();
	list.output();
return 0;
}