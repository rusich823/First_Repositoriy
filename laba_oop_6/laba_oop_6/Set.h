#pragma once
#include <iostream>
#include <stdint.h>
#include "BoolVec.h"


class Set_ch: public BoolVec
{
public:
	Set_ch();
	Set_ch(const char* string);
	Set_ch(const Set_ch& other);
	virtual ~Set_ch() = default;

	Set_ch& operator=(const Set_ch& other);

	bool operator==(const Set_ch& other)const;
	bool operator!=(const Set_ch& other)const;
	Set_ch operator|(const Set_ch& other) const;


	bool contains(const char sim) const;
	uint32_t potenti()const;



private:
	static const uint32_t NUM_CHARS = 256;
};
