#include "bit_sort.h"
#include <iostream>
#include <fstream>
#include <string> 
#include <chrono>
#include <vector>
int main() {
	int array[] = { 1,0,4,-5,7,-9,10,3,5 };
	int max = 10;
	int k = 0;
	
	for (uint32_t i=0;i<9;i++) {
		array[i] ^= (1U<<31);
	}
	
	Bit_sort(array, 0, 8, 31);
	for (uint32_t i = 0; i < 9; i++) {
		array[i] ^= (1U << 31);
	}
	for (int i = 0; i < 9; i++) {
		
		std::cout << array[i ]<< " ";
	}
	std::cout << std::endl;
	std::cout << is_sorted(array, 9);

	return 0;
}