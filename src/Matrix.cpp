#include "Matrix.h"

Matrix::Matrix(size_t row, size_t col) : mRow{row}, mCol{col} {
  arr = std::vector<double>{};
  arr.reserve(row * col);
}

double &Matrix::at(size_t row, size_t col) {
  if (row >= mRow || col >= mCol) {
    throw std::invalid_argument("Invalid indices passed please check again");
  }
  return arr.at(row * mCol + col);
}

double &Matrix::operator[](size_t ind) {
  if (ind >= mRow * mCol) {
    throw std::invalid_argument("Invalid ind passed to array access");
  }
  return arr.at(ind);
}

Matrix &Matrix::operator+(const Matrix &o) {
  if (mRow != o.mRow || mCol != o.mCol) {
    throw std::invalid_argument("Matrix addition failed (invalid matrix size)");
  }

  for (size_t i{0}; i < o.mCol * o.mRow; i++) {
    arr[i] = arr[i] + o.arr[i];
  }
  return *this;
}

Matrix &Matrix::operator-(const Matrix &o) {
  if (mRow != o.mRow || mCol != o.mCol) {
    throw std::invalid_argument("Matrix addition failed (invalid matrix size)");
  }

  for (size_t i{0}; i < o.mCol * o.mRow; i++) {
    arr[i] = arr[i] - o.arr[i];
  }
  return *this;
}

Matrix &Matrix::operator*(Matrix &o) {
  if (mRow != o.mCol || mCol != o.mRow) {
    throw std::invalid_argument("Invalid bounds for matrices");
  }
  Matrix *m = new Matrix(1, mRow);

  for (size_t i{0}; i < mRow; i++) {
    double sum = 0.0f;
    for (size_t j{0}; j < mCol; j++) {
      sum += this->at(i, j) * o.at(j, i);
    }
    m->at(0, i) = sum;
  }
  return *this;
}

Matrix &Matrix::transpose() {
  Matrix *m = new Matrix(mCol, mRow);
  for (size_t i{0}; i < mRow; i++) {
    for (size_t j{0}; j < mCol; j++) {
      m->at(j, i) = at(i, j);
    }
  }
  return *m;
}

Matrix &Matrix::hadamard(Matrix &o) {
  if (mRow != o.mRow || mCol != o.mCol) {
    throw std::invalid_argument("Invalid bounds for matrices");
  }

  for (size_t i{0}; i < mRow * mCol; i++) {
    (*this)[i] = (*this)[i] * (o[i]);
  }

  return *this;
}

Matrix &Matrix::operator*(double n) {
  for (size_t i{0}; i < mRow * mCol; i++) {
    (*this)[i] *= n;
  }
  return *this;
}
