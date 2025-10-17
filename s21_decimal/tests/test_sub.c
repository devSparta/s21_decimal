#include "test.h"

START_TEST(sub_01_basic) {
  s21_decimal a = dec_u(5, 0, 0, 0, 0), b = dec_u(2, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_int_eq_dec(r, 3);
}
END_TEST

START_TEST(sub_02_neg) {
  s21_decimal a = dec_u(2, 0, 0, 0, 1), b = dec_u(5, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_int_eq_dec(r, -7);
}
END_TEST

START_TEST(sub_03_scale) {
  s21_decimal a = dec_u(250, 0, 0, 2, 0);
  s21_decimal b = dec_u(75, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_float_eq_tol(r, 1.75f, 1e-7f);
}
END_TEST

START_TEST(sub_04_cancel) {
  s21_decimal a = dec_u(12345, 0, 0, 3, 0);
  s21_decimal b = dec_u(12345, 0, 0, 3, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(sub_05_overflow_pos) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  s21_decimal b = dec_u(1, 0, 0, 0, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_BIG);
}
END_TEST

START_TEST(sub_06_overflow_neg) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  s21_decimal b = dec_u(1, 0, 0, 0, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_SMALL);
}
END_TEST

START_TEST(sub_07_to_zero_sign) {
  s21_decimal a = dec_u(1, 0, 0, 0, 1);
  s21_decimal b = dec_u(1, 0, 0, 0, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_int_eq_dec(r, -2);
}
END_TEST

START_TEST(sub_08_frac) {
  s21_decimal a = dec_u(100, 0, 0, 2, 0);
  s21_decimal b = dec_u(33, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_float_eq_tol(r, 0.67f, 1e-6f);
}
END_TEST

START_TEST(sub_09_neg_minus_neg) {
  s21_decimal a = dec_u(300, 0, 0, 2, 1);
  s21_decimal b = dec_u(140, 0, 0, 2, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_float_eq_tol(r, -1.6f, 1e-6f);
}
END_TEST

START_TEST(sub_10_zero) {
  s21_decimal a = d0(), b = dec_u(999, 0, 0, 3, 0), r = d0();
  ck_assert_int_eq(s21_sub(a, b, &r), S21_OK);
  assert_float_eq_tol(r, -0.999f, 1e-7f);
}
END_TEST

Suite *suite_sub(void) {
  Suite *s = suite_create("s21_sub");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, sub_01_basic);
  tcase_add_test(tc, sub_02_neg);
  tcase_add_test(tc, sub_03_scale);
  tcase_add_test(tc, sub_04_cancel);
  tcase_add_test(tc, sub_05_overflow_pos);
  tcase_add_test(tc, sub_06_overflow_neg);
  tcase_add_test(tc, sub_07_to_zero_sign);
  tcase_add_test(tc, sub_08_frac);
  tcase_add_test(tc, sub_09_neg_minus_neg);
  tcase_add_test(tc, sub_10_zero);
  suite_add_tcase(s, tc);
  return s;
}
