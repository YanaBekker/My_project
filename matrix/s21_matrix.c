#include "s21_matrix.h"

int is_matrix_valid(const matrix_t *A) {
  int error = CODE_OK;
  if (A == NULL || A->rows <= 0 || A->columns <= 0 || A->matrix == NULL) {
    return INCORRECT_MATRIX;
  }
  for (int i = 0; i < A->rows; i++) {
    if (A->matrix[i] == NULL) {
      error = INCORRECT_MATRIX;
      break;
    }
  }
  return error;
}

void fill_matrix(double *value, matrix_t *A) {
  for (int i = 0, k = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++, k++) {
      A->matrix[i][j] = value[k];
    }
  }
}

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0 || result == NULL) {
    return INCORRECT_MATRIX;
  }
  result->matrix = (double **)calloc(rows, sizeof(double *));
  if (result->matrix == NULL) {
    return INCORRECT_MATRIX;
  }
  int error = CODE_OK;
  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)calloc(columns, sizeof(double));
    if (result->matrix[i] == NULL) {
      error = INCORRECT_MATRIX;
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      result->matrix = NULL;
      break;
    }
  }
  if (error == CODE_OK) {
    result->rows = rows;
    result->columns = columns;
  }
  return error;
}

void s21_remove_matrix(matrix_t *A) {
  if (A != NULL && A->matrix != NULL) {
    for (int i = 0; i < A->rows; i++) {
      if (A->matrix[i] != NULL) {
        free(A->matrix[i]);
        A->matrix[i] = NULL;
      }
    }
    A->rows = 0;
    A->columns = 0;
    free(A->matrix);
    A->matrix = NULL;
  }
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int eq = SUCCESS;
  if (is_matrix_valid(A) || is_matrix_valid(B) || A->columns != B->columns ||
      A->rows != B->rows) {
    return FAILURE;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > EPSILON) {
        return FAILURE;
      }
    }
  }
  return eq;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (is_matrix_valid(A) || is_matrix_valid(B) || result == NULL) {
    return INCORRECT_MATRIX;
  }
  if (A->columns != B->columns || A->rows != B->rows) {
    return CALCULATION_ERROR;
  }
  int error = s21_create_matrix(A->rows, A->columns, result);
  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  }
  return error;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (is_matrix_valid(A) || is_matrix_valid(B) || result == NULL) {
    return INCORRECT_MATRIX;
  }
  if (A->columns != B->columns || A->rows != B->rows) {
    return CALCULATION_ERROR;
  }
  int error = s21_create_matrix(A->rows, A->columns, result);
  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      }
    }
  }
  return error;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (is_matrix_valid(A) || result == NULL) {
    return INCORRECT_MATRIX;
  }
  int error = s21_create_matrix(A->rows, A->columns, result);
  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }
  return error;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (is_matrix_valid(A) || is_matrix_valid(B) || result == NULL) {
    return INCORRECT_MATRIX;
  }
  if (A->columns != B->rows) {
    return CALCULATION_ERROR;
  }
  int error = s21_create_matrix(A->rows, B->columns, result);
  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < B->columns; j++) {
        result->matrix[i][j] = 0;
        for (int k = 0; k < A->columns; k++) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
      }
    }
  }
  return error;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  if (is_matrix_valid(A) || result == NULL) {
    return INCORRECT_MATRIX;
  }
  int error = s21_create_matrix(A->columns, A->rows, result);
  if (!error) {
    for (int i = 0; i < A->columns; i++) {
      for (int j = 0; j < A->rows; j++) {
        result->matrix[i][j] = A->matrix[j][i];
      }
    }
  }
  return error;
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (is_matrix_valid(A) || result == NULL) {
    return INCORRECT_MATRIX;
  }
  if (A->columns != A->rows) {
    return CALCULATION_ERROR;
  }
  int error = s21_create_matrix(A->rows, A->columns, result);
  if (!error) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        matrix_t minor;
        double det = 0.0;
        error = get_minor(A, i + 1, j + 1, &minor);
        if (!error && !s21_determinant(&minor, &det)) {
          result->matrix[i][j] = det * pow(-1, i + j);
        }
        s21_remove_matrix(&minor);
      }
    }
  }
  return error;
}

int s21_determinant(matrix_t *A, double *result) {
  if (is_matrix_valid(A)) {
    return INCORRECT_MATRIX;
  }
  if (A->columns != A->rows) {
    return CALCULATION_ERROR;
  }
  *result = 0.0;
  int error = CODE_OK;
  if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    for (int i = 0; i < A->columns && error == CODE_OK; i++) {
      matrix_t minor;
      double det = 0.0;
      error = get_minor(A, 1, i + 1, &minor);
      if (!error && !s21_determinant(&minor, &det)) {
        *result += pow(-1, i) * A->matrix[0][i] * det;
      }
      s21_remove_matrix(&minor);
    }
  }
  return error;
}

int get_minor(matrix_t *A, int row, int column, matrix_t *result) {
  if (is_matrix_valid(A)) {
    return INCORRECT_MATRIX;
  }
  if (A->columns != A->rows) {
    return CALCULATION_ERROR;
  }
  int error = s21_create_matrix(A->rows - 1, A->columns - 1, result);
  if (!error) {
    int minor_row = 0;
    for (int i = 0; i < A->rows; i++) {
      if (i != row - 1) {
        int minor_column = 0;
        for (int j = 0; j < A->columns; j++) {
          if (j != column - 1) {
            result->matrix[minor_row][minor_column] = A->matrix[i][j];
            minor_column++;
          }
        }
        minor_row++;
      }
    }
  }
  return error;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (is_matrix_valid(A)) {
    return INCORRECT_MATRIX;
  }
  double det = 0.0;
  if (A->columns != A->rows || s21_determinant(A, &det) ||
      fabs(det) <= EPSILON) {
    return CALCULATION_ERROR;
  }
  matrix_t complement_matrix;
  int error = s21_calc_complements(A, &complement_matrix);
  if (!error) {
    matrix_t complement_matrix_transpose;
    s21_transpose(&complement_matrix, &complement_matrix_transpose);
    s21_mult_number(&complement_matrix_transpose, 1 / det, result);
    s21_remove_matrix(&complement_matrix_transpose);
  }
  s21_remove_matrix(&complement_matrix);
  return error;
}
