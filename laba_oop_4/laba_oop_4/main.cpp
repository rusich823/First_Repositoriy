#include "BoolMatr.h"
#include <iostream>
#include <locale.h>
int main() {
    setlocale(LC_ALL, "Russian");
        const char* arr[] = {
        "1010",
        "0011",
        "0000"
        };
        BoolMatr m2(arr, 4, 3);
        BoolMatr m;
        m.input();
        m.output();
        std::cout << "Вес матрицы m2: " << m2.weight_matr() << std::endl;
        std::cout << "Вес 0 строки m2: " << m2.weiht_row(0) << "\n" << std::endl;

        std::cout << "Дизъюнкция всех строк (diz): " << m.diz() << std::endl;
        std::cout << "Конъюнкция всех строк (con): " << m.con() << "\n" << std::endl;

        std::cout << "Выполняется invwrt_id(1, 0):" << std::endl;
        m.invwrt_id(1, 0);
        std::cout << m << std::endl;

        std::cout << "Выполняется invert_k(0, 0, 1):" << std::endl;
        m.invert_k(0, 0, 1);
        std::cout << m << std::endl;

        std::cout << "Выполняется set_value(2, 0, true):" << std::endl;
        m.set_value(2, 0, true);
        std::cout << m << std::endl;

        std::cout << "Выполняется set_value_k(1, 1, 1, true):" << std::endl;
        m.set_value_k(1, 1, 1, true);
        std::cout << m << std::endl;

        std::cout << "Побитовая инверсия (~m):" << std::endl;
        std::cout << ~m << std::endl;

        std::cout << "Побитовое И (m & m2):" << std::endl;
        std::cout << (m & m2) << std::endl;
   
        return 0;
    }