#include "test.h"

START_TEST(tr_01_pos_frac) {
  s21_decimal a = dec_u(199, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, dec_u(1, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(tr_02_neg_frac) {
  s21_decimal a = dec_u(199, 0, 0, 2, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, dec_u(1, 0, 0, 0, 1)), 1);
}
END_TEST

START_TEST(tr_03_zero) {
  s21_decimal a = d0(), r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(tr_04_int) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, a), 1);
}
END_TEST

START_TEST(tr_05_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 0), r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(tr_06_bigscale) {
  s21_decimal a = dec_u(1000, 0, 0, 3, 0), r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, dec_u(1, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(tr_07_neg_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 1), r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(tr_08_roundtrip_int) {
  s21_decimal a;
  s21_from_int_to_decimal(-12345, &a);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, a), 1);
}
END_TEST

START_TEST(tr_09_neg_half) {
  s21_decimal a = dec_u(5, 0, 0, 1, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(tr_10_pos_half) {
  s21_decimal a = dec_u(5, 0, 0, 1, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_truncate(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(tr_11_null_out) {
  s21_decimal a = dec_from_i(42);
  ck_assert_int_eq(s21_truncate(a, NULL), S21_CALC_ERROR);
}
END_TEST

Suite *suite_truncate(void) {
  Suite *s = suite_create("s21_truncate");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, tr_01_pos_frac);
  tcase_add_test(tc, tr_02_neg_frac);
  tcase_add_test(tc, tr_03_zero);
  tcase_add_test(tc, tr_04_int);
  tcase_add_test(tc, tr_05_tiny);
  tcase_add_test(tc, tr_06_bigscale);
  tcase_add_test(tc, tr_07_neg_tiny);
  tcase_add_test(tc, tr_08_roundtrip_int);
  tcase_add_test(tc, tr_09_neg_half);
  tcase_add_test(tc, tr_10_pos_half);
  tcase_add_test(tc, tr_11_null_out);
  suite_add_tcase(s, tc);
  return s;
}
