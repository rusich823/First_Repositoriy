#include "Set.h"


Set_ch::Set_ch() :BoolVec(NUM_CHARS, false)
{
}

Set_ch::Set_ch(const char* string):BoolVec(NUM_CHARS, false) 
{
	if (string == nullptr) return;
	size_t leght = strlen(string);
	for (size_t i = 0; i < leght; i++) {
		uint8_t ind = static_cast<uint8_t>(string[i]);
		this->setValue(ind, true);
	}
}
Set_ch::Set_ch(const Set_ch& other) : BoolVec(other) 
{}
Set_ch& Set_ch::operator=(const Set_ch& other) 
{
	if (this != &other) {
		BoolVec::operator=(other);
	}
	return *this;
}
bool Set_ch::operator==(const Set_ch& other)const {
	if (this->weight() != other.weight()) return false;
	for (uint32_t i = 0; i < NUM_CHARS ; i++) {
		if ((*this)[i] != other[i]) return false;
	}
	return true;
}
bool Set_ch::operator!=(const Set_ch & other)const {
	return !(*this == other);
}

Set_ch Set_ch::operator|(const Set_ch& other) const {
	Set_ch res(*this);
	res |= other;
	return res;
}


bool Set_ch::contains(const char sim) const {
	uint8_t id = static_cast<uint8_t>(sim);
	return BoolVec::operator[](id);
}

uint32_t Set_ch::potenti()const {
	return weight();
}