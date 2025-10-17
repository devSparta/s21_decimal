#include "test.h"

START_TEST(ff_01_zero) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(0.0f, &d), S21_OK);
  ck_assert_int_eq(s21_is_equal(d, d0()), 1);
}
END_TEST

START_TEST(ff_02_small_err) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1e-29f, &d), S21_CONVERT_ERROR);
  ck_assert_int_eq(s21_is_equal(d, d0()), 1);
}
END_TEST

START_TEST(ff_03_boundary_small) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1e-28f, &d), S21_CONVERT_ERROR);
}
END_TEST

START_TEST(ff_04_large_err) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(INFINITY, &d), S21_CONVERT_ERROR);
}
END_TEST

START_TEST(ff_05_simple) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(123.5f, &d), S21_OK);
  assert_float_eq_tol(d, 123.5f, 1e-6f);
}
END_TEST

START_TEST(ff_06_round7) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.2345676f, &d), S21_OK);
  assert_float_eq_tol(d, 1.234568f, 1e-6f);
}
END_TEST

START_TEST(ff_07_neg) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(-0.125f, &d), S21_OK);
  assert_float_eq_tol(d, -0.125f, 1e-7f);
}
END_TEST

START_TEST(ff_08_strip_trailing) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1.0f, &d), S21_OK);
  ck_assert_int_eq(s21_get_scale(&d), 0);
  assert_int_eq_dec(d, 1);
}
END_TEST

START_TEST(ff_09_nan_inf) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(NAN, &d), S21_CONVERT_ERROR);
  ck_assert_int_eq(s21_from_float_to_decimal(INFINITY, &d), S21_CONVERT_ERROR);
}
END_TEST

START_TEST(ff_10_round7_edge) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(9.9999999f, &d), S21_OK);
  assert_float_eq_tol(d, 10.0f, 1e-5f);
}
END_TEST

START_TEST(ff_11_null_dst) {
  ck_assert_int_eq(s21_from_float_to_decimal(1.23f, NULL), S21_CONVERT_ERROR);
}
END_TEST

Suite *suite_from_float_to_decimal(void) {
  Suite *s = suite_create("s21_from_float_to_decimal");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, ff_01_zero);
  tcase_add_test(tc, ff_02_small_err);
  tcase_add_test(tc, ff_03_boundary_small);
  tcase_add_test(tc, ff_04_large_err);
  tcase_add_test(tc, ff_05_simple);
  tcase_add_test(tc, ff_06_round7);
  tcase_add_test(tc, ff_07_neg);
  tcase_add_test(tc, ff_08_strip_trailing);
  tcase_add_test(tc, ff_09_nan_inf);
  tcase_add_test(tc, ff_10_round7_edge);
  tcase_add_test(tc, ff_11_null_dst);
  suite_add_tcase(s, tc);
  return s;
}
