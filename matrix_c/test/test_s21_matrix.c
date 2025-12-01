#include "test_s21_matrix.h"

int main() {
  Suite *tests[] = {test_s21_create_matrix(),    test_s21_remove_matrix(),
                    test_s21_eq_matrix(),        test_s21_sum_matrix(),
                    test_s21_sub_matrix(),       test_s21_mult_number(),
                    test_s21_mult_matrix(),      test_s21_transpose(),
                    test_s21_calc_complements(), test_s21_determinant(),
                    test_s21_inverse_matrix(),   NULL};

  for (int i = 0; tests[i] != NULL; i++) {
    SRunner *sr = srunner_create(tests[i]);

    srunner_set_fork_status(sr, CK_NOFORK);
    srunner_run_all(sr, CK_NORMAL);

    srunner_free(sr);
  }

  return 0;
}