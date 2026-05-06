#ifndef __NEURAL_NETWORK
#pragma once
#include "Default_Includes.h"

class Matrix {
public:
  Matrix(size_t row, size_t col);
  double &at(size_t row, size_t col);
  double &operator[](size_t ind);
  ~Matrix() = default;
  Matrix(const Matrix &) = default;
  Matrix(Matrix &&) = default;

  // Returns itself
  Matrix &operator+(const Matrix &);
  Matrix &operator-(const Matrix &);
  Matrix &hadamard(Matrix &m);
  Matrix &operator*(double n);

  // Returns a new transposed matrix, make sure to delete old matrix after that
  Matrix &transpose();
  // This one returns a matrix but it ends up being a vector in the end
  Matrix &operator*(Matrix &);

private:
  std::vector<double> arr{};
  const size_t mRow;
  const size_t mCol;
};

#endif
