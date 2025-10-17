#include "test.h"

START_TEST(dt_f_01_zero) {
  float x = 42.f;
  ck_assert_int_eq(s21_from_decimal_to_float(d0(), &x), S21_OK);
  ck_assert_float_eq_tol(x, 0.0f, 1e-9f);
}
END_TEST

START_TEST(dt_f_02_pos) {
  float x = 0.0f;
  s21_decimal d = dec_u(12345, 0, 0, 3, 0);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert_msg(fabsf(x - 12.345f) < 1e-6f, "got %.9g", x);
}
END_TEST

START_TEST(dt_f_03_neg) {
  float x = 0.0f;
  s21_decimal d = dec_u(125, 0, 0, 2, 1);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert_msg(fabsf(x + 1.25f) < 1e-7f, "got %.9g", x);
}
END_TEST

START_TEST(dt_f_04_large) {
  float x = 0.0f;
  s21_decimal d = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert(x > 1e20f);
}
END_TEST

START_TEST(dt_f_05_tiny) {
  float x = 0.0f;
  s21_decimal d = dec_u(1, 0, 0, 28, 0);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert(x > 0.0f && x < 1e-25f);
}
END_TEST

START_TEST(dt_f_06_no_nan) {
  float x = 0.0f;
  s21_decimal d = d1();
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert(!isnan(x));
}
END_TEST

START_TEST(dt_f_07_scale0) {
  float x = 0.0f;
  s21_decimal d = dec_u(777, 0, 0, 0, 0);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert_msg(fabsf(x - 777.0f) < 1e-6f, "got %.9g", x);
}
END_TEST

START_TEST(dt_f_08_scaleN) {
  float x = 0.0f;
  s21_decimal d = dec_u(777, 0, 0, 3, 0);  // 0.777
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert_msg(fabsf(x - 0.777f) < 1e-6f, "got %.9g", x);
}
END_TEST

START_TEST(dt_f_09_sign0) {
  float x = 0.0f;
  s21_decimal d = dec_u(0, 0, 0, 0, 1);  // -0 -> +0
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert_float_eq_tol(x, 0.0f, 1e-9f);
}
END_TEST

START_TEST(dt_f_10_mix) {
  float x = 0.0f;
  s21_decimal d = dec_u(3141592, 0, 0, 6, 0);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &x), S21_OK);
  ck_assert_msg(fabsf(x - 3.141592f) < 2e-6f, "got %.9g", x);
}
END_TEST

START_TEST(dt_f_11_null_dst) {
  s21_decimal a = dec_from_i(77);
  ck_assert_int_eq(s21_from_decimal_to_float(a, NULL), S21_CONVERT_ERROR);
}
END_TEST

Suite *suite_from_decimal_to_float(void) {
  Suite *s = suite_create("s21_from_decimal_to_float");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, dt_f_01_zero);
  tcase_add_test(tc, dt_f_02_pos);
  tcase_add_test(tc, dt_f_03_neg);
  tcase_add_test(tc, dt_f_04_large);
  tcase_add_test(tc, dt_f_05_tiny);
  tcase_add_test(tc, dt_f_06_no_nan);
  tcase_add_test(tc, dt_f_07_scale0);
  tcase_add_test(tc, dt_f_08_scaleN);
  tcase_add_test(tc, dt_f_09_sign0);
  tcase_add_test(tc, dt_f_10_mix);
  tcase_add_test(tc, dt_f_11_null_dst);
  suite_add_tcase(s, tc);
  return s;
}
