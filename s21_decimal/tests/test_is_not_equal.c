#include "test.h"

START_TEST(ne_01_zero_signs) {
  s21_decimal a = dec_u(0, 0, 0, 0, 0);
  s21_decimal b = dec_u(0, 0, 0, 0, 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(ne_02_diff_signs) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0);
  s21_decimal b = dec_u(123, 0, 0, 0, 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(ne_03_diff_mag) {
  s21_decimal a = dec_u(2, 0, 0, 0, 0);
  s21_decimal b = dec_u(3, 0, 0, 0, 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(ne_04_equal_scaled) {
  s21_decimal a = dec_u(100, 0, 0, 2, 0);
  s21_decimal b = dec_u(1, 0, 0, 0, 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(ne_05_equal_neg) {
  s21_decimal a = dec_u(42, 0, 0, 1, 1);
  s21_decimal b = dec_u(420, 0, 0, 2, 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(ne_06_large) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  s21_decimal b = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(ne_07_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 0);
  s21_decimal b = d0();
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(ne_08_zero_eq) {
  s21_decimal a = d0();
  s21_decimal b = d0();
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(ne_09_scale) {
  s21_decimal a = dec_u(2500, 0, 0, 3, 0);
  s21_decimal b = dec_u(25, 0, 0, 1, 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(ne_10_diff2) {
  s21_decimal a = dec_u(7, 0, 0, 0, 0);
  s21_decimal b = dec_u(7, 0, 0, 1, 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

Suite *suite_is_not_equal(void) {
  Suite *s = suite_create("s21_is_not_equal");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, ne_01_zero_signs);
  tcase_add_test(tc, ne_02_diff_signs);
  tcase_add_test(tc, ne_03_diff_mag);
  tcase_add_test(tc, ne_04_equal_scaled);
  tcase_add_test(tc, ne_05_equal_neg);
  tcase_add_test(tc, ne_06_large);
  tcase_add_test(tc, ne_07_tiny);
  tcase_add_test(tc, ne_08_zero_eq);
  tcase_add_test(tc, ne_09_scale);
  tcase_add_test(tc, ne_10_diff2);
  suite_add_tcase(s, tc);
  return s;
}
