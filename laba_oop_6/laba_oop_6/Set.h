#pragma once
#include <string>
#include <cstring>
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

	virtual void output() const ;
	virtual void input() ;


	Set_ch& operator=(const Set_ch& other);
	Set_ch operator+(const char sim) const;
	Set_ch operator-(const char sim) const;
	bool operator==(const Set_ch& other)const;
	bool operator!=(const Set_ch& other)const;
	Set_ch operator|(const Set_ch& other) const;
	Set_ch operator&(const Set_ch& other) const;
	Set_ch operator~() const;
	Set_ch operator/(const Set_ch& other) const;
	Set_ch& operator|=(const Set_ch& other);
	Set_ch& operator&=(const Set_ch& other);
	Set_ch& operator/=(const Set_ch& other);
	Set_ch& operator+=(const char sim);
	Set_ch& operator-=(const char sim);

	char minElement() const;
	char maxElement() const;


	bool contains(const char sim) const;
	uint32_t potenti()const;



private:
	static const uint32_t NUM_CHARS = 256;
};
std::ostream& operator<<(std::ostream& out, const Set_ch& set);
std::istream& operator>>(std::istream& in, Set_ch& set);