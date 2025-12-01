#include "test_s21_matrix.h"

START_TEST(test_1) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &A);
  fill_matrix(value, &B);
  int res = s21_sub_matrix(&A, &B, &result);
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
  double value1[] = {1.001, 2.0, 3.0002313, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double value2[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {0.001, 0.0, 0.0002313, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_sub_matrix(&A, &B, &result);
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

START_TEST(test_3) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value1[] = {1.00000000000015235,
                     2.0,
                     3.000000000000023135235,
                     4.0,
                     5.0,
                     6.0,
                     7.0000000000003242,
                     8.0,
                     9.0};
  double value2[] = {
      1.0000000000001, 2.0, 3.00000000000002313, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double real[] = {0.00000000000023213,
                   0.0,
                   0.000000000000041626,
                   0.0,
                   0.0,
                   0.0,
                   0.0,
                   0.0,
                   0.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_sub_matrix(&A, &B, &result);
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

START_TEST(test_4) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows + 1, columns, &B);
  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_5) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  s21_create_matrix(rows, columns + 1, &A);
  s21_create_matrix(rows, columns, &B);
  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_6) {
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.000001, 2.0, 3.0000002313, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &B);
  int res = s21_sub_matrix(NULL, &B, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_7) {
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value[] = {1.000001, 2.0, 3.0000002313, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value, &B);
  int res = s21_sub_matrix(&B, NULL, &result);
  ck_assert_int_eq(res, INCORRECT_MATRIX);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_8) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 3;
  int columns = 3;
  double value1[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  double value2[] = {-1.0, -2.0, -3.0, -4.0, -5.0, -6.0, -7.0, -8.0, -9.0};
  double real[] = {2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0, 18.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_sub_matrix(&A, &B, &result);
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

START_TEST(test_9) {
  matrix_t A;
  matrix_t B;
  matrix_t result;
  int rows = 4;
  int columns = 2;
  double value1[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
  double value2[] = {-1.0, -2.0, -3.0, -4.0, -5.0, -6.0, -7.0, -8.0};
  double real[] = {2.0, 4.0, 6.0, 8.0, 10.0, 12.0, 14.0, 16.0};
  s21_create_matrix(rows, columns, &A);
  s21_create_matrix(rows, columns, &B);
  fill_matrix(value1, &A);
  fill_matrix(value2, &B);
  int res = s21_sub_matrix(&A, &B, &result);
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

Suite *test_s21_sub_matrix() {
  Suite *s = suite_create("\033[33m S21_SUB_MATRIX \033[0m");
  TCase *tc = tcase_create("\033[31m test s21_sub_matrix \033[0m");

  tcase_add_test(tc, test_1);
  tcase_add_test(tc, test_2);
  tcase_add_test(tc, test_3);
  tcase_add_test(tc, test_4);
  tcase_add_test(tc, test_5);
  tcase_add_test(tc, test_6);
  tcase_add_test(tc, test_7);
  tcase_add_test(tc, test_8);
  tcase_add_test(tc, test_9);

  suite_add_tcase(s, tc);
  return s;
}