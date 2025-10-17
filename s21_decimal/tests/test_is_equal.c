#include "test.h"

START_TEST(eq_01_zero_signs) {
  s21_decimal a = dec_u(0, 0, 0, 0, 0);
  s21_decimal b = dec_u(0, 0, 0, 0, 1);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_02_same_pos) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0);
  s21_decimal b = dec_u(123, 0, 0, 0, 0);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_03_same_neg) {
  s21_decimal a = dec_u(123, 0, 0, 0, 1);
  s21_decimal b = dec_u(123, 0, 0, 0, 1);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_04_diff_signs) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0);
  s21_decimal b = dec_u(123, 0, 0, 0, 1);
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(eq_05_scale_eq) {
  s21_decimal a = dec_u(100, 0, 0, 2, 0);
  s21_decimal b = dec_u(1, 0, 0, 0, 0);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_06_large) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  s21_decimal b = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_07_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 0);
  s21_decimal b = d0();
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

START_TEST(eq_08_scale_diff_equal) {
  s21_decimal a = dec_u(250, 0, 0, 2, 0);
  s21_decimal b = dec_u(25, 0, 0, 1, 0);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_09_big_scale_equal) {
  s21_decimal a = dec_u(1234567, 0, 0, 6, 0);
  s21_decimal b = dec_u(12345670, 0, 0, 7, 0);
  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(eq_10_diff) {
  s21_decimal a = dec_u(2, 0, 0, 0, 0);
  s21_decimal b = dec_u(3, 0, 0, 0, 0);
  ck_assert_int_eq(s21_is_equal(a, b), 0);
}
END_TEST

Suite *suite_is_equal(void) {
  Suite *s = suite_create("s21_is_equal");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, eq_01_zero_signs);
  tcase_add_test(tc, eq_02_same_pos);
  tcase_add_test(tc, eq_03_same_neg);
  tcase_add_test(tc, eq_04_diff_signs);
  tcase_add_test(tc, eq_05_scale_eq);
  tcase_add_test(tc, eq_06_large);
  tcase_add_test(tc, eq_07_tiny);
  tcase_add_test(tc, eq_08_scale_diff_equal);
  tcase_add_test(tc, eq_09_big_scale_equal);
  tcase_add_test(tc, eq_10_diff);
  suite_add_tcase(s, tc);
  return s;
}
