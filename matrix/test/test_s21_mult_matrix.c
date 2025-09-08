#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {30.0, 36.0, 42.0, 66.0, 81.0, 96.0, 102.0, 126.0, 150.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_2) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows - 1, columns + 1, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_3) {
  matrix_t A;
  matrix_t B;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows - 1, columns + 1, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_mult_matrix(&A, &B, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_4) {
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &B);
  int res = s21_mult_matrix(NULL, &B, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_5) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 4;
  int columns = 2;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
  double real[] = {11.0, 14.0, 17.0, 20.0, 23.0, 30.0, 37.0, 44.0,
                   35.0, 46.0, 57.0, 68.0, 47.0, 62.0, 77.0, 92.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(columns, rows, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < A.rows; i++) {
    for (int j = 0; j < B.columns; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_6) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 2;
  int columns = 4;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
  double real[] = {50.0, 60.0, 114.0, 140.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(columns, rows, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CODE_OK);
  for (int i = 0, k = 0; i < A.rows; i++) {
    for (int j = 0; j < B.columns; j++, k++) {
      ck_assert_double_eq_tol(result.matrix[i][j], real[k], EPSILON);
    }
  }
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}
END_TEST

Suite *test_s21_mult_matrix() {
  Suite *s = suite_create("\033[33m S21_MULT_MATRIX \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_mult_matrix \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);

  suite_add_tcase(s, tc);
  return s;
}