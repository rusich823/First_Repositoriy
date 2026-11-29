#include "BoolMatr.h"
#include <iostream>

int main() {
    const char* arr[] = {
    "1010",
    "0011",
    "0000"
    };
    BoolMatr m(arr, 4, 3);
    //std::cout << m << std::endl;
    //std::cout << m.diz()<< std::endl;
    //std::cout << m.con() << std::endl;
    //m.invwrt_id(1, 0);
    //std::cout << m << std::endl;
    m.invert_k(0,0, 1);
    std::cout << m << std::endl;
    m.set_value(2, 0, true);
    std::cout << m << std::endl;
    m.set_value_k(1, 1, 1, true);
    std::cout << m << std::endl;
    return 0;
}