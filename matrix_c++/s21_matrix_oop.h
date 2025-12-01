#ifndef __S21_MATRIX_OOP_H__
#define __S21_MATRIX_OOP_H__
#define EPSILON 1e-6

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdexcept>

class S21Matrix {
 private:
  // attributes
  int _rows, _cols;  // rows and columns attributes
  double** _p;       // pointer to the memory where the matrix will be allocated

 public:
  S21Matrix();                        // default constructor
  S21Matrix(int rows, int cols);      // parameterized constructor
  S21Matrix(const S21Matrix& other);  // copy constructor
  S21Matrix(S21Matrix&& other);       // move constructor
  ~S21Matrix();                       // destructor

  // some operators overloads
  S21Matrix operator+(const S21Matrix& other);
  S21Matrix operator-(const S21Matrix& other);
  S21Matrix operator*(const S21Matrix& other);
  S21Matrix operator*(const double num);
  bool operator==(const S21Matrix& other) const;
  S21Matrix& operator=(const S21Matrix& other);  // assignment operator overload
  S21Matrix& operator+=(const S21Matrix& other);
  S21Matrix& operator-=(const S21Matrix& other);
  S21Matrix& operator*=(const S21Matrix& other);
  S21Matrix& operator*=(const double num);
  double& operator()(int row, int col);  // index operator overload

  // some public methods
  bool EqMatrix(const S21Matrix& other) const;
  void SumMatrix(const S21Matrix& other);
  void SubMatrix(const S21Matrix& other);
  void MulNumber(const double num);
  void MulMatrix(const S21Matrix& other);
  S21Matrix Transpose();
  S21Matrix CalcComplements();
  double Determinant();
  S21Matrix InverseMatrix();
  S21Matrix GetMinor(int row, int col);

  int GetRows() const;
  int GetCols() const;

  void setRows(const int new_rows);
  void setCols(const int new_cols);
};

#endif