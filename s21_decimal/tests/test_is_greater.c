#include "test.h"

START_TEST(gt_01_basic) {
  ck_assert_int_eq(s21_is_greater(dec_u(2, 0, 0, 0, 0), dec_u(1, 0, 0, 0, 0)),
                   1);
}
END_TEST

START_TEST(gt_02_equal) {
  ck_assert_int_eq(s21_is_greater(dec_u(5, 0, 0, 0, 0), dec_u(5, 0, 0, 0, 0)),
                   0);
}
END_TEST

START_TEST(gt_03_signs) {
  ck_assert_int_eq(s21_is_greater(dec_u(1, 0, 0, 0, 0), dec_u(1, 0, 0, 0, 1)),
                   1);
}
END_TEST

START_TEST(gt_04_bneg) {
  ck_assert_int_eq(s21_is_greater(dec_u(2, 0, 0, 0, 1), dec_u(3, 0, 0, 0, 1)),
                   1);
}
END_TEST

START_TEST(gt_05_scale) {
  ck_assert_int_eq(s21_is_greater(dec_u(20, 0, 0, 1, 0), dec_u(2, 0, 0, 0, 0)),
                   0);
}
END_TEST

START_TEST(gt_06_sc2) {
  ck_assert_int_eq(s21_is_greater(dec_u(201, 0, 0, 2, 0), dec_u(2, 0, 0, 0, 0)),
                   1);
}
END_TEST

START_TEST(gt_07_zeros) {
  ck_assert_int_eq(s21_is_greater(dec_u(0, 0, 0, 0, 0), dec_u(0, 0, 0, 0, 1)),
                   0);
}
END_TEST

START_TEST(gt_08_large) {
  ck_assert_int_eq(
      s21_is_greater(dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0),
                     dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1)),
      1);
}
END_TEST

/*START_TEST(gt_09_tiny)  { ck_assert_int_eq(s21_is_greater(dec_u(1,0,0,28,0),
 * d0()), 0); } END_TEST*/

START_TEST(gt_10_tn) {
  ck_assert_int_eq(s21_is_greater(dec_u(1, 0, 0, 28, 1), d0()), 0);
}
END_TEST

START_TEST(cmp_mag_diff_at_high_word) {
  s21_decimal x = dec_u(0, 0, 1, 0, 0);
  s21_decimal y = dec_u(0, 0, 2, 0, 0);
  ck_assert(s21_is_less(x, y));
}
END_TEST

START_TEST(cmp_mag_diff_at_mid_word) {
  s21_decimal x = dec_u(0, 1, 0, 0, 0);
  s21_decimal y = dec_u(0, 2, 0, 0, 0);
  ck_assert(s21_is_less(x, y));
}
END_TEST

Suite *suite_is_greater(void) {
  Suite *s = suite_create("s21_is_greater");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, gt_01_basic);
  tcase_add_test(tc, gt_02_equal);
  tcase_add_test(tc, gt_03_signs);
  tcase_add_test(tc, gt_04_bneg);
  tcase_add_test(tc, gt_05_scale);
  tcase_add_test(tc, gt_06_sc2);
  tcase_add_test(tc, gt_07_zeros);
  tcase_add_test(tc, gt_08_large);
  // tcase_add_test(tc, gt_09_tiny);
  tcase_add_test(tc, gt_10_tn);
  tcase_add_test(tc, cmp_mag_diff_at_high_word);
  tcase_add_test(tc, cmp_mag_diff_at_mid_word);
  suite_add_tcase(s, tc);
  return s;
}
