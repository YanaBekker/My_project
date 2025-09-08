#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  matrix_t result;
  double number = 2.0;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0, 18.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_mult_number(&A, number, &result);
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
  double number = -2.0;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {-2.0, -4.0, -6.0, -8.0, -10.0, -12.0, -14.0, -16.0, -18.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_mult_number(&A, number, &result);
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

START_TEST(test_3) {
  matrix_t result;
  double number = -2.0;
  int res = s21_mult_number(NULL, number, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_4) {
  matrix_t A;
  double number = -2.0;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_mult_number(&A, number, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_5) {
  matrix_t A;
  matrix_t result;
  double number = 2.0000000000214124;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0, 18.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_mult_number(&A, number, &result);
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

START_TEST(test_6) {
  matrix_t A;
  matrix_t result;
  int number = 2.0;
  int rows = 4;
  int columns = 2;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
  double real[] = {2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_mult_number(&A, number, &result);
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

Suite *test_s21_mult_number() {
  Suite *s = suite_create("\033[33m S21_MULT_NUMBER \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_mult_number \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);

  suite_add_tcase(s, tc);
  return s;
}