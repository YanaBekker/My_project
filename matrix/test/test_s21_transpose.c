#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  matrix_t result;
  int rows = 2;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  double real[] = {1.0, 4.0, 2.0, 5.0, 3.0, 6.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < A.columns; i++) {
    for (int j = 0; j < A.rows; j++, k++) {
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
  int columns = 2;
  double real[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  double value[] = {1.0, 4.0, 2.0, 5.0, 3.0, 6.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < A.columns; i++) {
    for (int j = 0; j < A.rows; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_3) {
  matrix_t A;
  int rows = 3;
  int columns = 2;
  double value[] = {1.0, 4.0, 2.0, 5.0, 3.0, 6.0};
  s21_create_matrix(rows, columns, &A);
  fill_matrix(value, &A);
  int res = s21_transpose(&A, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_4) {
  matrix_t result;
  int res = s21_transpose(NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

Suite *test_s21_transpose() {
  Suite *s = suite_create("\033[33m S21_TRANSPOSE \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_transpose \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);

  suite_add_tcase(s, tc);
  return s;
}