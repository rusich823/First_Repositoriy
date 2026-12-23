#include <iostream>
#include "Set.h"


int main() {

	setlocale(LC_ALL, "Russian");

	Set_ch a;
	std::cout << "Введите строку для множества A: ";
	std::cin >> a;

	Set_ch b("hello");

	std::cout << "A  " << a << " мощность: " << a.potenti() << std::endl;
	std::cout << "B  " << b << " мощность: " << b.potenti() << std::endl;

	std::cout << "Min в B  " << b.minElement() << ", Max в B  " << b.maxElement() << std::endl;
	std::cout << "Есть ли 'e' в B: " << b.contains('e') << std::endl;

	std::cout << "A | B: " << (a | b) << std::endl;
	std::cout << "A & B: " << (a & b) << std::endl;
	std::cout << "A / B: " << (a / b) << std::endl;
	std::cout << "Мощность ~B: " << (~b).potenti() << std::endl;

	b += '!';
	b -= 'l';
	std::cout << "B после +'!' и -'l': " << b <<  std::endl;

	Set_ch c = b;
	std::cout << "B == C: " << (b == c) << ", A != B: " << (a != b) << std::endl;





	return 0;
}