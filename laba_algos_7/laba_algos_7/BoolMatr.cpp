#include "BoolMatr.h"


BoolMatr::BoolMatr(uint32_t rows, uint32_t cols, bool val) {
    cols_ = cols;
    for (uint32_t i = 0; i < rows; i++) {
        BoolVec row(cols,val);
        matr_ += row;
    }
}
BoolMatr::BoolMatr(const char** matrix, uint32_t cols, uint32_t rows) {
    if (matrix == nullptr) return;
    cols_ = cols;
    for (uint32_t i = 0; i < rows; i++) {
        BoolVec row(matrix[i]);
        matr_ += row;
    }
}
int BoolMatr::getcols() const {
    return cols_;
}
int BoolMatr::getrows() const {
    return matr_.getLength();
}

void BoolMatr::swap(BoolMatr& other) {
    uint32_t tmp = cols_;
    cols_ = other.cols_;
    other.cols_ = tmp;
    matr_.swap(other.matr_);
}
BoolVec& BoolMatr::operator[](const uint32_t index) {
    return matr_[index];
}

const BoolVec& BoolMatr::operator[](const uint32_t index) const {
    return matr_[index];
}

std::istream& operator>>(std::istream& inputStream, BoolMatr& boolmat) {
    uint32_t rows, cols;
    inputStream >> rows >> cols;
    BoolMatr temp (rows, cols, false);
    for (uint32_t i= 0; i < rows;i++) {
        inputStream >> temp[i];
    }
    boolmat.swap(temp);
    return inputStream;
}
std::ostream& operator<<(std::ostream& outputStream, const BoolMatr& boolVec) {
    for (uint32_t i = 0; i < boolVec.getrows(); i++) {
        outputStream << boolVec[i] << std::endl;
    }
    return outputStream;
}
uint32_t BoolMatr::weight_matr() const {
    uint32_t count = 0;
    for (uint32_t i = 0; i < this->getrows(); i++) {
        count += matr_[i].weight();
    }
    return count;
}
uint32_t BoolMatr::weiht_row(uint32_t j) const {
    return matr_[j].weight();
}
BoolVec BoolMatr::diz() const {
    BoolVec vec(cols_,false);
    for (uint32_t i = 0; i < this->getrows(); i++) {
        vec |= matr_[i ];
    }
    return vec;
}
BoolVec BoolMatr::con() const {
    if (getrows() == 0) return BoolVec();
    BoolVec vec(cols_, true);
    for (uint32_t i = 0; i < this->getrows(); i++) {
        vec &= matr_[i];
    }
    return vec;
}
void BoolMatr::invwrt_id(uint32_t rov, uint32_t kol) {
    if (rov >= getrows() || kol >= cols_) return;
    matr_[rov][kol] = ~matr_[rov][kol];
}
void BoolMatr::invert_k(uint32_t rov, uint32_t i, uint32_t k) {
    if (rov >= getrows() || i+k > cols_) return;
    for (uint32_t j = i; j < i+k; j++) {
        matr_[rov][j] = ~matr_[rov][j];
    }
}
void BoolMatr::set_value(uint32_t rov, uint32_t ko, bool val) {
    if (rov >= getrows() || ko >= cols_) return;
    matr_[rov][ko] = val;
}
void BoolMatr::set_value_k(uint32_t rov, uint32_t i, uint32_t k, bool val) {
    if (rov >= getrows() || i + k > cols_) return;
    for (uint32_t j = i; j < i + k; j++) {
        matr_[rov][j] = val;
    }
}

BoolMatr BoolMatr::operator&(const BoolMatr& other) const {
    BoolMatr res(*this);
    res &= other;
    return res;
   /* BoolMatr mat(getrows(), cols_, false);
    for (uint32_t i = 0; i < getrows(); i++) {
        mat[i] = (*this)[i] & other[i];
    }
    return mat;*/
}
BoolMatr& BoolMatr::operator&=(const BoolMatr& other) {
    if (getrows() != other.getrows() || cols_ != other.cols_) return *this;
    for (uint32_t i = 0; i < getrows(); i++) {
        (*this)[i]&= other[i];
    }
    return *this;
}
BoolMatr BoolMatr::operator|(const BoolMatr& other) const {
    BoolMatr res(*this);
    res |= other; return res;
}
BoolMatr& BoolMatr::operator|=(const BoolMatr& other) {
    if (getrows() != other.getrows() || cols_ != other.cols_) return *this;
    for (uint32_t i = 0; i < getrows(); i++) {
        (*this)[i] |= other[i];
    }
    return *this;
}
BoolMatr BoolMatr::operator^(const BoolMatr& other) const {
    BoolMatr res(*this);
    res ^= other; return res;
}
BoolMatr& BoolMatr::operator^=(const BoolMatr& other) {
    if (getrows() != other.getrows() || cols_ != other.cols_) return *this;
    for (uint32_t i = 0; i < getrows(); i++) {
        (*this)[i] ^= other[i];
    }
    return *this;
}
    BoolMatr BoolMatr::operator~() const{
        BoolMatr res(*this);
        for (uint32_t i = 0; i < getrows(); i++) {
             res[i] = ~res[i];
        }
        return res;
    }


   void BoolMatr::input() {
       uint32_t row = 0;
       uint32_t col = 0;
       std::cout <<" vvedi  matr " << ":" << std::endl;
       std::cin >> row>> col ;
       BoolMatr matr(row, col, false);
       for (uint32_t i = 0; i < row; i++) {
           for (uint32_t j = 0; j < col; j++) {
               char val;
               std::cin >> val;
               if (val != '0' && val != '1') return;
               matr[i].setValue(j, val=='1');
           }
       }
       std::cout << std::endl;
       swap(matr);
   }
   void BoolMatr::output() const{
       std::cout << *this << std::endl;
   }