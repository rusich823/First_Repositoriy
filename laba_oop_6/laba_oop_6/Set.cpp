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

Set_ch Set_ch::operator&(const Set_ch& other) const {
	Set_ch res(*this);
	res &= other;
	return res;
}

Set_ch Set_ch::operator~() const {
	Set_ch res(*this);
	res.invert();
	return res;
}

Set_ch Set_ch::operator/(const Set_ch& other) const {
	return *this & (~other);
}

bool Set_ch::contains(const char sim) const {
	uint8_t id = static_cast<uint8_t>(sim);
	return BoolVec::operator[](id);
}

uint32_t Set_ch::potenti()const {
	return weight();
}

void Set_ch::output() const {
	bool first = true;
	for (uint32_t i = 0; i < NUM_CHARS; i++) {
		if ((*this)[i]) {
			if (!first) std::cout << ", ";
			std::cout << "'" << static_cast<char>(i) << "'";
			first = false;
		}
	}
	std::cout << std::endl;
}

void Set_ch::input()
{
	std::string str;
	std::getline(std::cin >> std::ws, str);

	*this = Set_ch();
	for (size_t i = 0; i < str.size(); i++) {
		uint8_t ind = static_cast<uint8_t>(str[i]);
		this->setValue(ind, true);
	}
}
Set_ch& Set_ch::operator|=(const Set_ch& other)
{
	BoolVec::operator|=(other);
	return *this;
}

Set_ch& Set_ch::operator&=(const Set_ch& other)
{
	BoolVec::operator&=(other);
	return *this;
}

Set_ch& Set_ch::operator/=(const Set_ch& other)
{
	*this = *this / other;
	return *this;
}

Set_ch& Set_ch::operator+=(const char sim)
{
	uint8_t ind = static_cast<uint8_t>(sim);
	this->setValue(ind, true);
	return *this;
}	

Set_ch& Set_ch::operator-=(const char sim)
{
	uint8_t ind = static_cast<uint8_t>(sim);
	this->setValue(ind, false);
	return *this;
}

Set_ch Set_ch::operator+(const char sim) const {
	Set_ch res(*this);
	res += sim;
	return res;
}

Set_ch Set_ch::operator-(const char sim) const {
	Set_ch res(*this);
	res -= sim;
	return res;
}
char Set_ch::minElement() const {
	uint32_t idx = find_1();
	if (idx == NUM_CHARS) return '\0';
	return static_cast<char>(idx);
}

char Set_ch::maxElement() const {
	uint32_t idx = find_last_1();
	if (idx == NUM_CHARS) return '\0';
	return static_cast<char>(idx);
}

std::ostream& operator<<(std::ostream& out, const Set_ch& set) {
	set.output();
	return out;
}

std::istream& operator>>(std::istream& in, Set_ch& set) {
	set.input();
	return in;
}
