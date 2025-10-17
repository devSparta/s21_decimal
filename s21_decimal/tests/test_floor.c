#include "test.h"

START_TEST(fl_01_pos_frac) {
  s21_decimal a = dec_u(199, 0, 0, 2, 0);  // 1.99
  s21_decimal r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  assert_int_eq_dec(r, 1);
}
END_TEST

START_TEST(fl_02_neg_frac) {
  s21_decimal a = dec_u(199, 0, 0, 2, 1);  // -1.99
  s21_decimal r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  assert_int_eq_dec(r, -2);
}
END_TEST

START_TEST(fl_03_zero) {
  s21_decimal a = d0(), r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(fl_04_int) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, a), 1);
}
END_TEST

START_TEST(fl_05_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 0), r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(fl_06_neg_tiny) {
  s21_decimal a = dec_u(1, 0, 0, 28, 1), r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  assert_int_eq_dec(r, -1);
}
END_TEST

START_TEST(fl_07_neg_half) {
  s21_decimal a = dec_u(5, 0, 0, 1, 1);  // -0.5
  s21_decimal r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  assert_int_eq_dec(r, -1);
}
END_TEST

START_TEST(fl_08_pos_half) {
  s21_decimal a = dec_u(5, 0, 0, 1, 0);  // 0.5 -> 0
  s21_decimal r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  assert_int_eq_dec(r, 0);
}
END_TEST

START_TEST(fl_09_neg_int) {
  s21_decimal a = dec_u(123, 0, 0, 0, 1), r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(a, r), 1);
}
END_TEST

START_TEST(fl_10_mix) {
  s21_decimal a = dec_u(125, 0, 0, 2, 1);  // -1.25 -> -2
  s21_decimal r = d0();
  ck_assert_int_eq(s21_floor(a, &r), S21_OK);
  assert_int_eq_dec(r, -2);
}
END_TEST

Suite *suite_floor(void) {
  Suite *s = suite_create("s21_floor");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, fl_01_pos_frac);
  tcase_add_test(tc, fl_02_neg_frac);
  tcase_add_test(tc, fl_03_zero);
  tcase_add_test(tc, fl_04_int);
  tcase_add_test(tc, fl_05_tiny);
  tcase_add_test(tc, fl_06_neg_tiny);
  tcase_add_test(tc, fl_07_neg_half);
  tcase_add_test(tc, fl_08_pos_half);
  tcase_add_test(tc, fl_09_neg_int);
  tcase_add_test(tc, fl_10_mix);
  suite_add_tcase(s, tc);
  return s;
}
