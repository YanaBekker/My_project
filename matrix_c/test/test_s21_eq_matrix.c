#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  matrix_t B;
  int rows = 2;
  int colums = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &A);
  s21_create_matrix(rows, colums, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_2) {
  matrix_t B;
  int rows = 2;
  int colums = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &B);
  fill_matrix(value, &B);
  int res = s21_eq_matrix(NULL, &B);
  ck_assert_int_eq(res, FAILURE);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_3) {
  matrix_t A;
  int rows = 2;
  int colums = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &A);
  fill_matrix(value, &A);
  int res = s21_eq_matrix(&A, NULL);
  ck_assert_int_eq(res, FAILURE);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_4) {
  int res = s21_eq_matrix(NULL, NULL);
  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(test_5) {
  matrix_t A;
  matrix_t B;
  int rows = 2;
  int colums = 3;
  double value1[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  double value2[] = {1.0, 2.0, 3.1, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &A);
  s21_create_matrix(rows, colums, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_6) {
  matrix_t A;
  matrix_t B;
  int rows = 2;
  int colums = 3;
  double value1[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  double value2[] = {1.0, 2.0, 3.000000000001, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &A);
  s21_create_matrix(rows, colums, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_7) {
  matrix_t A;
  matrix_t B;
  int rows = 2;
  int colums = 3;
  double value1[] = {1.0, 2.0, 3.0, 4.0, 5.00003, 6.0};
  double value2[] = {1.0, 2.0, 3.000000000001, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &A);
  s21_create_matrix(rows, colums, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_8) {
  matrix_t A;
  matrix_t B;
  int rows = 2;
  int colums = 3;
  double value1[] = {1.0, 2.0, 3.0, 4.0, 5.00000000003, 6.0};
  double value2[] = {1.0, 2.0, 3.000000000001, 4.0, 5.0, 6.0};
  s21_create_matrix(rows, colums, &A);
  s21_create_matrix(rows, colums, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *test_s21_eq_matrix() {
  Suite *s = suite_create("\033[33m S21_EQ_MATRIX \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_eq_matrix \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);
  tcase_add_test(tc, test_7);
  tcase_add_test(tc, test_8);

  suite_add_tcase(s, tc);
  return s;
}