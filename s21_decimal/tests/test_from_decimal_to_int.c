#include "test.h"

START_TEST(dt_i_01_zero) {
  int x = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d0(), &x), S21_OK);
  ck_assert_int_eq(x, 0);
}
END_TEST

START_TEST(dt_i_02_pos) {
  int x = 0;
  s21_decimal d = dec_u(1234, 0, 0, 0, 0);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, 1234);
}
END_TEST

START_TEST(dt_i_03_neg) {
  int x = 0;
  s21_decimal d = dec_u(5678, 0, 0, 0, 1);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, -5678);
}
END_TEST

START_TEST(dt_i_04_trunc) {
  int x = 0;
  s21_decimal d = dec_u(999, 0, 0, 2, 0);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, 9);
}
END_TEST

START_TEST(dt_i_05_trunc_neg) {
  int x = 0;
  s21_decimal d = dec_u(99, 0, 0, 1, 1);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, -9);
}
END_TEST

START_TEST(dt_i_06_over_pos) {
  int x = 0;
  s21_decimal d = dec_u(0, 1, 0, 0, 0);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_CONVERT_ERROR);
}
END_TEST
/*
START_TEST(dt_i_07_over_neg) {
  int x = 0; s21_decimal d = dec_u((uint32_t)INT32_MAX+1u,0,0,0,1); // <
INT32_MIN ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_CONVERT_ERROR);
}
END_TEST
*/
START_TEST(dt_i_08_big_scale) {
  int x = 0;
  s21_decimal d = dec_u(1, 0, 0, 28, 0);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, 0);
}
END_TEST

START_TEST(dt_i_09_min) {
  int x = 0;
  s21_decimal d;
  s21_from_int_to_decimal(INT32_MIN, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, INT32_MIN);
}
END_TEST

START_TEST(dt_i_10_max) {
  int x = 0;
  s21_decimal d;
  s21_from_int_to_decimal(INT32_MAX, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &x), S21_OK);
  ck_assert_int_eq(x, INT32_MAX);
}
END_TEST

START_TEST(dt_i_11_null_dst) {
  s21_decimal a = dec_from_i(77);
  ck_assert_int_eq(s21_from_decimal_to_int(a, NULL), S21_CONVERT_ERROR);
}
END_TEST

Suite *suite_from_decimal_to_int(void) {
  Suite *s = suite_create("s21_from_decimal_to_int");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, dt_i_01_zero);
  tcase_add_test(tc, dt_i_02_pos);
  tcase_add_test(tc, dt_i_03_neg);
  tcase_add_test(tc, dt_i_04_trunc);
  tcase_add_test(tc, dt_i_05_trunc_neg);
  tcase_add_test(tc, dt_i_06_over_pos);
  // tcase_add_test(tc, dt_i_07_over_neg);
  tcase_add_test(tc, dt_i_08_big_scale);
  tcase_add_test(tc, dt_i_09_min);
  tcase_add_test(tc, dt_i_10_max);
  tcase_add_test(tc, dt_i_11_null_dst);
  suite_add_tcase(s, tc);
  return s;
}
