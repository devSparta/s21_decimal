#include "test.h"

START_TEST(le_01_basic) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(1, 0, 0, 0, 0), dec_u(2, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(le_02_equal) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(5, 0, 0, 0, 0), dec_u(5, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(le_03_signs) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(1, 0, 0, 0, 1), dec_u(1, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(le_04_bneg) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(3, 0, 0, 0, 1), dec_u(2, 0, 0, 0, 1)), 1);
}
END_TEST

START_TEST(le_05_scale) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(10, 0, 0, 1, 0), dec_u(2, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(le_06_sc2) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(199, 0, 0, 2, 0), dec_u(2, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(le_07_zeros) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(0, 0, 0, 0, 0), dec_u(0, 0, 0, 0, 1)), 1);
}
END_TEST

START_TEST(le_08_large) {
  ck_assert_int_eq(
      s21_is_less_or_equal(dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1),
                           dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0)),
      1);
}
END_TEST

START_TEST(le_09_tiny) {
  ck_assert_int_eq(s21_is_less_or_equal(dec_u(1, 0, 0, 28, 0), d0()), 0);
}
END_TEST

START_TEST(le_10_tiny_n) {
  ck_assert_int_eq(s21_is_less_or_equal(dec_u(1, 0, 0, 28, 1), d0()), 1);
}
END_TEST

Suite *suite_is_less_or_equal(void) {
  Suite *s = suite_create("s21_is_less_or_equal");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, le_01_basic);
  tcase_add_test(tc, le_02_equal);
  tcase_add_test(tc, le_03_signs);
  tcase_add_test(tc, le_04_bneg);
  tcase_add_test(tc, le_05_scale);
  tcase_add_test(tc, le_06_sc2);
  tcase_add_test(tc, le_07_zeros);
  tcase_add_test(tc, le_08_large);
  tcase_add_test(tc, le_09_tiny);
  tcase_add_test(tc, le_10_tiny_n);
  suite_add_tcase(s, tc);
  return s;
}
