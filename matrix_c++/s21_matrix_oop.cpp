#include "s21_matrix_oop.h"

S21Matrix::S21Matrix() {
  _rows = 3;
  _cols = 3;
  // that is how memory allocation works in C++
  _p = new double*[_rows]();
  for (int i = 0; i < _rows; i++) {
    _p[i] = new double[_cols]();
  }
}

/* : <attribute_name>(value) syntax helps to automatically fill attributes with
values */
S21Matrix::S21Matrix(int rows, int cols) : _rows(rows), _cols(cols) {
  if (_rows < 1 || _cols < 1) {
    throw std::invalid_argument(
        "Incorrect input, row and column index cannot be negative");
  }
  _p = new double*[_rows]();
  for (int i = 0; i < _rows; i++) {
    _p[i] = new double[_cols]();
  }
}

S21Matrix::S21Matrix(const S21Matrix& other)
    : _rows(other._rows), _cols(other._cols) {
  _p = new double*[_rows]();
  for (int i = 0; i < _rows; i++) {
    _p[i] = new double[_cols]();
    /* standard cpp function: copies memory of other._cols * sizeof(double)
       from other.p[i] pointer to _p[i] pointer */
    std::memcpy(_p[i], other._p[i], _cols * sizeof(double));
  }
}

S21Matrix::S21Matrix(S21Matrix&& other) {
  if (this != &other) {
    _p = other._p;
    _rows = other._rows;
    _cols = other._cols;
    other._p = nullptr;
    other._rows = 0;
    other._cols = 0;
  }
}

S21Matrix::~S21Matrix() {
  if (_p) {
    // free
    for (int i = 0; i < _rows; i++) {
      delete[] _p[i];
    }
    delete[] _p;
  }
}

bool S21Matrix::EqMatrix(const S21Matrix& other) const {
  if (_rows != other._rows || _cols != other._cols) {
    return false;
  }
  for (auto i = 0; i < _rows; i++) {
    for (auto j = 0; j < _cols; j++) {
      if (fabs(_p[i][j] - other._p[i][j]) > EPSILON) {
        return false;
      }
    }
  }

  return true;
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
  // exception throwing example
  if (_rows != other._rows || _cols != other._cols) {
    throw std::out_of_range(
        "Incorrect input, matrices should have the same size");
  }
  for (auto i = 0; i < _rows; i++) {
    for (auto j = 0; j < _cols; j++) {
      _p[i][j] += other._p[i][j];
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix& other) {
  // exception throwing example
  if (_rows != other._rows || _cols != other._cols) {
    throw std::out_of_range(
        "Incorrect input, matrices should have the same size");
  }
  for (auto i = 0; i < _rows; i++) {
    for (auto j = 0; j < _cols; j++) {
      _p[i][j] -= other._p[i][j];
    }
  }
}

void S21Matrix::MulNumber(const double num) {
  for (int i = 0; i < _rows; i++) {
    for (int j = 0; j < _cols; j++) {
      _p[i][j] *= num;
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix& other) {
  if (_cols != other._rows) {
    throw std::out_of_range("Incorrect input, matrices must be compatible");
  }

  S21Matrix result(_rows, other._cols);
  for (int i = 0; i < _rows; i++) {
    for (int j = 0; j < other._cols; j++) {
      result._p[i][j] = 0;
      for (int k = 0; k < _cols; k++) {
        result._p[i][j] += _p[i][k] * other._p[k][j];
      }
    }
  }
  *this = result;
}

S21Matrix S21Matrix::Transpose() {
  S21Matrix result(_cols, _rows);
  for (int i = 0; i < _cols; i++) {
    for (int j = 0; j < _rows; j++) {
      result._p[i][j] = _p[j][i];
    }
  }
  return result;
}

S21Matrix S21Matrix::CalcComplements() {
  if (_rows != _cols) {
    throw std::out_of_range("Incorrect input, the matrix must be square");
  }
  S21Matrix result(_rows, _cols);

  for (int i = 0; i < _rows; i++) {
    for (int j = 0; j < _cols; j++) {
      S21Matrix minor;

      minor = GetMinor(i + 1, j + 1);
      result._p[i][j] = minor.Determinant() * pow(-1, i + j);
    }
  }
  return result;
}

double S21Matrix::Determinant() {
  if (_rows != _cols) {
    throw std::out_of_range("Incorrect input, the matrix must be square");
  }
  double result = 0;
  if (_rows == 1) {
    result = _p[0][0];
  } else if (_rows == 2) {
    result = _p[0][0] * _p[1][1] - _p[0][1] * _p[1][0];
  } else {
    for (int i = 0; i < _cols; i++) {
      S21Matrix minor;
      minor = GetMinor(1, i + 1);
      result += pow(-1, i) * _p[0][i] * minor.Determinant();
    }
  }
  return result;
}

S21Matrix S21Matrix::InverseMatrix() {
  double det = Determinant();
  if (_cols != _rows || fabs(det) <= EPSILON) {
    throw std::logic_error(
        "Matrix is singular (determinant is zero), cannot calculate inverse");
  }
  S21Matrix complement_matrix;
  complement_matrix = CalcComplements();
  S21Matrix complement_matrix_transpose = complement_matrix.Transpose();
  complement_matrix_transpose.MulNumber(1 / det);
  return complement_matrix_transpose;
}

S21Matrix S21Matrix::GetMinor(int row, int col) {
  if (_rows != _cols) {
    throw std::out_of_range("Incorrect input, the matrix must be square");
  }
  S21Matrix result(_rows - 1, _cols - 1);

  int minor_row = 0;
  for (int i = 0; i < _rows; i++) {
    if (i != row - 1) {
      int minor_column = 0;
      for (int j = 0; j < _cols; j++) {
        if (j != col - 1) {
          result._p[minor_row][minor_column] = _p[i][j];
          minor_column++;
        }
      }
      minor_row++;
    }
  }

  return result;
}
// operator overload example
S21Matrix S21Matrix::operator+(const S21Matrix& other) {
  S21Matrix res = *this;
  res += other;
  return res;
}

S21Matrix S21Matrix::operator-(const S21Matrix& other) {
  S21Matrix res = *this;
  res -= other;
  return res;
}

S21Matrix S21Matrix::operator*(const S21Matrix& other) {
  S21Matrix res = *this;
  res *= other;
  return res;
}

S21Matrix S21Matrix::operator*(const double num) {
  S21Matrix res = *this;
  res *= num;
  return res;
}

bool S21Matrix::operator==(const S21Matrix& other) const {
  return EqMatrix(other);
}

S21Matrix& S21Matrix::operator=(const S21Matrix& other) {
  if (this != &other) {
    for (int i = 0; i < _rows; i++) {
      delete[] _p[i];
    }
    delete[] _p;
    _rows = other._rows;
    _cols = other._cols;
    _p = new double*[_rows];
    for (int i = 0; i < _rows; i++) {
      _p[i] = new double[_cols];
      std::memcpy(_p[i], other._p[i], _cols * sizeof(double));
    }
  }
  return *this;
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& other) {
  SumMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator-=(const S21Matrix& other) {
  SubMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const S21Matrix& other) {
  MulMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator*=(const double num) {
  MulNumber(num);
  return *this;
}
// index operator overload
double& S21Matrix::operator()(int row, int col) {
  if (row < 0 || row >= _rows || col < 0 || col >= _cols) {
    throw std::out_of_range("Incorrect input, index is out of range");
  }
  return _p[row][col];
}

int S21Matrix::GetRows() const { return _rows; }

int S21Matrix::GetCols() const { return _cols; }

void S21Matrix::setRows(const int new_rows) {
  if (new_rows < 1) {
    throw std::invalid_argument("Number of rows must be positive");
  }

  if (new_rows == _rows) {
    return;
  }

  double** new_p = new double*[new_rows]();
  int rows_to_copy = fmin(_rows, new_rows);

  for (int i = 0; i < rows_to_copy; i++) {
    new_p[i] = new double[_cols]();
    std::memcpy(new_p[i], _p[i], _cols * sizeof(double));
  }

  for (int i = _rows; i < new_rows; i++) {
    new_p[i] = new double[_cols]();
  }

  for (int i = 0; i < _rows; i++) {
    delete[] _p[i];
  }
  delete[] _p;

  _p = new_p;
  _rows = new_rows;
}
void S21Matrix::setCols(const int new_cols) {
  if (new_cols < 1) {
    throw std::invalid_argument("Number of columns must be positive");
  }

  if (new_cols == _cols) {
    return;
  }

  for (int i = 0; i < _rows; i++) {
    double* new_row = new double[new_cols]();

    int cols_to_copy = fmin(_cols, new_cols);
    std::memcpy(new_row, _p[i], cols_to_copy * sizeof(double));
    delete[] _p[i];
    _p[i] = new_row;
  }

  _cols = new_cols;
}
