#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {2.0, 5.0, 7.0, 6.0, 3.0, 4.0, 5.0, -2.0, -3.0};
  double real[] = {1.0, -1.0, 1.0, -38.0, 41.0, -34.0, 27.0, -29.0, 24.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_2) {
  matrix_t A;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_3) {
  matrix_t A;
  matrix_t result;
  int rows = 2;
  int columns = 2;
  double value[] = {1.0, 2.0, 3.0, 4.0};
  double real[] = {-2.0, 1.0, 1.5, -0.5};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_4) {
  matrix_t A;
  matrix_t result;
  int rows = 5;
  int columns = 4;
  double value[] = {45.147, 2.0,   3.0,  4.0,  66.2, 6.0,  7.0,
                    8.0,    9.0,   10.0, 11.0, 12.0, 20.6, 14.0,
                    15.0,   56.34, 17.0, 18.0, 19.0, 20.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_5) {
  matrix_t result;
  int res = s21_inverse_matrix(NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_6) {
  matrix_t A;
  matrix_t result;
  int rows = 4;
  int columns = 4;
  double value[] = {44.0, 3.0,  2.0,  1.0, 5.0,  6.0,  72.0, 8.0,
                    12.0, 11.0, 10.0, 9.0, 13.0, 14.0, 15.0, 16.0};
  double real[] = {1.0 / 40.0,  0.0,          -17.0 / 1000.0,   1.0 / 125,
                   -3.0 / 80.0, -1.0 / 130.0, 8919.0 / 26000.0, -607.0 / 3250.0,
                   0.0,         1.0 / 65.0,   8.0 / 1625.0,     -17.0 / 1625.0,
                   1.0 / 80.0,  -1.0 / 130.0, -1513.0 / 5200.0, 149.0 / 650.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

Suite *test_s21_inverse_matrix() {
  Suite *s = suite_create("\033[33m S21_INVERSE_MATRIX \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_inverse_matrix \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);

  suite_add_tcase(s, tc);
  return s;
}