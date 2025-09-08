#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  s21_create_matrix(10, 1, &A);
  s21_remove_matrix(&A);
  ck_assert_int_eq(A.columns, 0);
  ck_assert_int_eq(A.rows, 0);
  ck_assert_ptr_eq(A.matrix, NULL);
}
END_TEST

Suite *test_s21_remove_matrix() {
  Suite *s = suite_create("\033[33m S21_REMOVE_MATRIX \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_remove_matrix \033[0m");

  tcase_add_test(tc, test_1);

  suite_add_tcase(s, tc);
  return s;
}