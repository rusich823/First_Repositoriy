#include "Top_sort.h"
#include "BoolMatr.h"
#include <stdint.h>
#include <vector>
#include <locale.h>
#include <iostream>
int main() {
    setlocale(LC_ALL, "Russian");
    const char* arr[] = {
      "0000000",
      "1000000",
      "0000000",
      "0000100",
      "1010000",
      "0110100",
      "1000100"
    };
    BoolMatr m2(arr, 7, 7);
    std::vector<int> result = Top_sort(m2, 7);
    for (int i = 0; i < 7 ; i++) {
        std::cout << result[i] << "  ";
    }
}