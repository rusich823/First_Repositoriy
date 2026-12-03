#pragma once
#include "BoolVec.h"
#include"Temple_array.h"

class BoolMatr
{
public:
	
	BoolMatr() = default;
	BoolMatr(uint32_t rows, uint32_t cols, bool val);
	BoolMatr(const BoolMatr& other) = default;
	BoolMatr(const char** matrix, uint32_t cols, uint32_t rows);
	~BoolMatr() = default;

	BoolMatr& operator=(const BoolMatr& other) = default;
	BoolMatr operator&(const BoolMatr& other) const;
	BoolMatr& operator&=(const BoolMatr& other) ;
	BoolMatr operator|(const BoolMatr& other) const;
	BoolMatr& operator|=(const BoolMatr& other);
	BoolMatr operator^(const BoolMatr& other) const;
	BoolMatr& operator^=(const BoolMatr& other);
	BoolMatr operator~() const;

	int getcols() const;
	int getrows() const;

	friend std::istream& operator>>(std::istream& inputStream, BoolMatr& boolmat);
    friend std::ostream& operator<<(std::ostream& outputStream, const BoolMatr& boolVec);

	void swap(BoolMatr& other);
	void invwrt_id(uint32_t rov, uint32_t kol);
	void invert_k(uint32_t rov, uint32_t i, uint32_t k);
	void set_value(uint32_t rov, uint32_t ko, bool val);
	void set_value_k(uint32_t rov, uint32_t i, uint32_t k, bool val);
	void input();
	void output() const;


	BoolVec& operator[](const uint32_t index);
	BoolVec diz() const;
	BoolVec con() const;
	const BoolVec& operator[](const uint32_t index) const;

	uint32_t weight_matr() const;
	uint32_t weiht_row(uint32_t j) const;
private:
	DynamicArray<BoolVec> matr_;
	uint32_t cols_=0;
};

