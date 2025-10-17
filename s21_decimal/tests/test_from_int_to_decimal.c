#include "test.h"

START_TEST(fi_01_zero) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(0, &d), S21_OK);
  ck_assert_int_eq(s21_is_equal(d, d0()), 1);
}
END_TEST

START_TEST(fi_02_pos) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(123, &d), S21_OK);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  assert_int_eq_dec(d, 123);
}
END_TEST

START_TEST(fi_03_neg) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(-456, &d), S21_OK);
  assert_int_eq_dec(d, -456);
}
END_TEST

START_TEST(fi_04_min) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(INT32_MIN, &d), S21_OK);
  assert_int_eq_dec(d, INT32_MIN);
}
END_TEST

START_TEST(fi_05_max) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(INT32_MAX, &d), S21_OK);
  assert_int_eq_dec(d, INT32_MAX);
}
END_TEST

START_TEST(fi_06_scale_zero) {
  s21_decimal d;
  s21_from_int_to_decimal(7, &d);
  ck_assert_int_eq(s21_get_scale(&d), 0);
}
END_TEST

START_TEST(fi_07_sign_zero) {
  s21_decimal d;
  s21_from_int_to_decimal(0, &d);
  ck_assert_int_eq(s21_get_sign(&d), 0);
}
END_TEST

START_TEST(fi_08_roundtrip) {
  s21_decimal d;
  int x = -98765, y = 0;
  s21_from_int_to_decimal(x, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &y), S21_OK);
  ck_assert_int_eq(y, x);
}
END_TEST

START_TEST(fi_09_nonzero_bits23) {
  s21_decimal d;
  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(((uint32_t)d.bits[3]) &
                       ~((uint32_t)S21_SCALE_MASK | (uint32_t)S21_SIGN_MASK),
                   0u);
}
END_TEST

START_TEST(fi_10_mix) {
  s21_decimal d;
  s21_from_int_to_decimal(-1, &d);
  ck_assert_int_eq(s21_get_sign(&d), 1);
  ck_assert_int_eq(s21_get_scale(&d), 0);
}
END_TEST

START_TEST(fi_11_null_dst) {
  ck_assert_int_eq(s21_from_int_to_decimal(10, NULL), S21_CONVERT_ERROR);
}
END_TEST

Suite *suite_from_int_to_decimal(void) {
  Suite *s = suite_create("s21_from_int_to_decimal");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, fi_01_zero);
  tcase_add_test(tc, fi_02_pos);
  tcase_add_test(tc, fi_03_neg);
  tcase_add_test(tc, fi_04_min);
  tcase_add_test(tc, fi_05_max);
  tcase_add_test(tc, fi_06_scale_zero);
  tcase_add_test(tc, fi_07_sign_zero);
  tcase_add_test(tc, fi_08_roundtrip);
  tcase_add_test(tc, fi_09_nonzero_bits23);
  tcase_add_test(tc, fi_10_mix);
  tcase_add_test(tc, fi_11_null_dst);
  suite_add_tcase(s, tc);
  return s;
}
