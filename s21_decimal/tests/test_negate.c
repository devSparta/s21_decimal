#include "test.h"

START_TEST(ng_01_pos) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 1);
  assert_int_eq_dec(r, -123);
}
END_TEST

START_TEST(ng_02_neg) {
  s21_decimal a = dec_u(123, 0, 0, 0, 1), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 0);
  assert_int_eq_dec(r, 123);
}
END_TEST

START_TEST(ng_03_zero_plus) {
  s21_decimal a = dec_u(0, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 0);
}
END_TEST

START_TEST(ng_04_zero_minus) {
  s21_decimal a = dec_u(0, 0, 0, 0, 1), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 0);
}
END_TEST

START_TEST(ng_05_scale_keep) {
  s21_decimal a = dec_u(123, 0, 0, 2, 0), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_scale(&r), 2);
  assert_float_eq_tol(r, -1.23f, 1e-6f);
}
END_TEST

START_TEST(ng_06_large) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 1);
}
END_TEST

START_TEST(ng_07_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 0), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 1);
}
END_TEST

START_TEST(ng_08_roundtrip) {
  s21_decimal a = dec_u(314, 0, 0, 2, 0), r = d0(), back = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  ck_assert_int_eq(s21_negate(r, &back), S21_OK);
  ck_assert_int_eq(s21_is_equal(a, back), 1);
}
END_TEST

START_TEST(ng_09_mix1) {
  s21_decimal a = dec_u(999, 0, 0, 3, 1), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  assert_float_eq_tol(r, 0.999f, 1e-6f);
}
END_TEST

START_TEST(ng_10_mix2) {
  s21_decimal a = dec_u(5, 0, 0, 1, 1), r = d0();
  ck_assert_int_eq(s21_negate(a, &r), S21_OK);
  assert_float_eq_tol(r, 0.5f, 1e-6f);
}
END_TEST

START_TEST(ng_11_null_out) {
  s21_decimal a = dec_from_i(42);
  ck_assert_int_eq(s21_negate(a, NULL), S21_CALC_ERROR);
}
END_TEST

Suite *suite_negate(void) {
  Suite *s = suite_create("s21_negate");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, ng_01_pos);
  tcase_add_test(tc, ng_02_neg);
  tcase_add_test(tc, ng_03_zero_plus);
  tcase_add_test(tc, ng_04_zero_minus);
  tcase_add_test(tc, ng_05_scale_keep);
  tcase_add_test(tc, ng_06_large);
  tcase_add_test(tc, ng_07_tiny);
  tcase_add_test(tc, ng_08_roundtrip);
  tcase_add_test(tc, ng_09_mix1);
  tcase_add_test(tc, ng_10_mix2);
  tcase_add_test(tc, ng_11_null_out);
  suite_add_tcase(s, tc);
  return s;
}
