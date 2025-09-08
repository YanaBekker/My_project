#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  double result;
  int rows = 1;
  int columns = 1;
  s21_create_matrix(rows, columns, &A);
  A.matrix[0][0] = 100.0;
  int res = s21_determinant(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  ck_assert_double_eq_tol(result, 100.0, EPSILON);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_2) {
  matrix_t A;
  double result;
  int rows = 2;
  int columns = 2;
  double value[] = {1.0, 2.0, 3.0, 4.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_determinant(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  ck_assert_double_eq_tol(result, -2.0, EPSILON);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_3) {
  matrix_t A;
  double result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_determinant(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  ck_assert_double_eq_tol(result, 0.0, EPSILON);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_4) {
  matrix_t A;
  double result;
  int rows = 4;
  int columns = 4;
  double value[] = {5.0, 2.0,  3.0,  4.0,  5.0,  7.0,  7.0,  8.0,
                    9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_determinant(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  ck_assert_double_eq_tol(result, -16.0, EPSILON);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_5) {
  matrix_t A;
  double result;
  int rows = 5;
  int columns = 5;
  double value[] = {45.147, 2.0,  3.0,  4.0,  66.2, 6.0,  7.0,   8.0,  9.0,
                    10.0,   11.0, 12.0, 20.6, 14.0, 15.0, 56.34, 17.0, 18.0,
                    19.0,   20.0, 21.0, 22.0, 23.0, 24.0, 25.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_determinant(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  ck_assert_double_eq_tol(result, -562888.224, EPSILON);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_6) {
  matrix_t A;
  double result;
  int rows = 5;
  int columns = 4;
  double value[] = {45.147, 2.0,   3.0,  4.0,  66.2, 6.0,  7.0,
                    8.0,    9.0,   10.0, 11.0, 12.0, 20.6, 14.0,
                    15.0,   56.34, 17.0, 18.0, 19.0, 20.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_determinant(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_7) {
  double result;
  int res = s21_determinant(NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

Suite *test_s21_determinant() {
  Suite *s = suite_create("\033[33m S21_DETERMINANT \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_determinant \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);
  tcase_add_test(tc, test_7);

  suite_add_tcase(s, tc);
  return s;
}