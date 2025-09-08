#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  int rows = -1;
  int columns = 1;
  int res = s21_create_matrix(rows, columns, &A);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_2) {
  matrix_t A;
  int rows = 0;
  int columns = 0;
  int res = s21_create_matrix(rows, columns, &A);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_3) {
  matrix_t A;
  int rows = 1;
  int columns = -1;
  int res = s21_create_matrix(rows, columns, &A);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_4) {
  int rows = 3;
  int columns = 2;
  int res = s21_create_matrix(rows, columns, NULL);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
}
END_TEST

START_TEST(test_5) {
  matrix_t A;
  int rows = 3;
  int columns = 2;
  int res = s21_create_matrix(rows, columns, &A);
  ck_assert_int_eq(res, CODE_OK);
  ck_assert_int_eq(A.rows, rows);
  ck_assert_int_eq(A.columns, columns);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_6) {
  matrix_t A;
  int rows = 3;
  int columns = 2;
  A.matrix = NULL;
  int res = s21_create_matrix(rows, columns, &A);
  ck_assert_int_eq(res, 0);
  s21_remove_matrix(&A);
}
END_TEST

Suite *test_s21_create_matrix() {
  Suite *s = suite_create("\033[33m S21_CREATE_MATRIX \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_create_matrix \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);

  suite_add_tcase(s, tc);
  return s;
}
