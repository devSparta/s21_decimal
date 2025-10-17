#include "test.h"

static void add_suite(SRunner *sr, Suite *(*maker)(void)) {
  Suite *s = maker();
  srunner_add_suite(sr, s);
}

int main(void) {
  SRunner *sr = srunner_create(NULL);

  add_suite(sr, suite_is_equal);
  add_suite(sr, suite_is_not_equal);
  add_suite(sr, suite_is_less);
  add_suite(sr, suite_is_less_or_equal);
  add_suite(sr, suite_is_greater);
  add_suite(sr, suite_is_greater_or_equal);

  add_suite(sr, suite_add);
  add_suite(sr, suite_sub);
  add_suite(sr, suite_mul);
  add_suite(sr, suite_div);

  add_suite(sr, suite_from_int_to_decimal);
  add_suite(sr, suite_from_float_to_decimal);
  add_suite(sr, suite_from_decimal_to_int);
  add_suite(sr, suite_from_decimal_to_float);

  add_suite(sr, suite_truncate);
  add_suite(sr, suite_floor);
  add_suite(sr, suite_round);
  add_suite(sr, suite_negate);

  srunner_run_all(sr, CK_ENV);
  int nf = srunner_ntests_failed(sr);
  srunner_free(sr);
  return nf == 0 ? 0 : 1;
}
