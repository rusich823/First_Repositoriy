#include "Top_sort.h"
#include "BoolMatr.h"
#include <stdint.h>
#include <vector>


std::vector<int> Top_sort(BoolMatr matr,const uint32_t n) {
	BoolVec v0(n, 0);
	BoolVec v1(n, 0);
	BoolVec v2(n, 0);
	std::vector <int> mat;
	while (v0.weight() != n) {
		v1 = matr.diz();
		v2 = ~v1 & ~v0;
		if (v2.weight() == 0) {
			std::cout << "в графе цикл" << std::endl;
			return std::vector<int>();
		}
		for (uint32_t i = 0; i < n; i++) {
			if (v2[i] == true) {
				mat.push_back(i+1);
				v0.setValue(i, true);
				matr.set_value_k(i, 0, n , false);
			}
		}
	}
	return  mat;
}