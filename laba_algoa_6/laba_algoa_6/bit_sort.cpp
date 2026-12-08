#include "bit_sort.h"
	
void Bit_sort(int* array,int l,int r,int k) {
	if (l >= r ||  k<0) return;
	int i = l, j = r ;
		while (i <= j) {
			for (; i <= j && (array[i] & 1 << k) ==0 ; i++);
			for (; i <= j && (array[j] & 1 << k) != 0;)j--;
			if (i < j) {
				int c = array[i];
				array[i] = array[j];
				array[j] = c;
				i++; j--;
			}
		}
		Bit_sort(array, l, j,k-1);
		Bit_sort(array, i, r,k-1);
}



bool is_sorted(int const* mass, int const n) {
	for (int i = 0; i < n - 1; i++) {
		if (mass[i] > mass[i + 1]) {
			return false;
		}
	}
	return true;
}
