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
        m2.output();
        std::vector<int> result = Top_sort(m2, 7);
        for (int i = 0; i < 7; i++) {
            std::cout << result[i] << "  ";
        }
        std::cout << std::endl;
       /* пример матрицы 12 12
            000000000000
            000000000000
            000000010000
            000000000000
            000000000000
            000000000001
            000000000000
            000001000000
            000100000100
            000000000000
            000000000000
            001000000000
            
            4 4
        0000
        1000
        0000
        0110

            
            
            
            */
        BoolMatr m;
        m.input();
        std::vector<int> res = Top_sort(m, m.getrows());
        for (int i = 0; i < res.size(); i++) {
            std::cout << res[i] << "  ";
        }
    }