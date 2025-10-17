#include "test.h"

START_TEST(rd_01_pos_down) {
  s21_decimal a = dec_u(149, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  assert_int_eq_dec(r, 1);
}
END_TEST

START_TEST(rd_02_pos_up) {
  s21_decimal a = dec_u(151, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  assert_int_eq_dec(r, 2);
}
END_TEST

START_TEST(rd_03_pos_half) {
  s21_decimal a = dec_u(5, 0, 0, 1, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  assert_int_eq_dec(r, 1);
}
END_TEST

START_TEST(rd_04_neg_half) {
  s21_decimal a = dec_u(5, 0, 0, 1, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  assert_int_eq_dec(r, -1);
}
END_TEST

START_TEST(rd_05_neg_up) {
  s21_decimal a = dec_u(151, 0, 0, 2, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  assert_int_eq_dec(r, -2);
}
END_TEST

START_TEST(rd_06_neg_down) {
  s21_decimal a = dec_u(149, 0, 0, 2, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  assert_int_eq_dec(r, -1);
}
END_TEST

START_TEST(rd_07_zero) {
  s21_decimal a = d0(), r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(rd_08_int) {
  s21_decimal a = dec_u(123, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(a, r), 1);
}
END_TEST

START_TEST(rd_09_tiny_pos) {
  s21_decimal a = dec_u(1, 0, 0, 28, 0), r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(rd_10_tiny_neg) {
  s21_decimal a = dec_u(1, 0, 0, 28, 1), r = d0();
  ck_assert_int_eq(s21_round(a, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST

START_TEST(rd_11_half_away) {
  s21_decimal d, r;
  ck_assert_int_eq(s21_from_float_to_decimal(0.5f, &d), S21_OK);
  ck_assert_int_eq(s21_round(d, &r), S21_OK);
  int x;
  ck_assert_int_eq(s21_from_decimal_to_int(r, &x), S21_OK);
  ck_assert_int_eq(x, 1);

  ck_assert_int_eq(s21_from_float_to_decimal(-0.5f, &d), S21_OK);
  ck_assert_int_eq(s21_round(d, &r), S21_OK);
  ck_assert_int_eq(s21_from_decimal_to_int(r, &x), S21_OK);
  ck_assert_int_eq(x, -1);

  ck_assert_int_eq(s21_from_float_to_decimal(1.5f, &d), S21_OK);
  ck_assert_int_eq(s21_round(d, &r), S21_OK);
  ck_assert_int_eq(s21_from_decimal_to_int(r, &x), S21_OK);
  ck_assert_int_eq(x, 2);
}
END_TEST

START_TEST(rd_12_null_out) {
  s21_decimal a = dec_from_i(42);
  ck_assert_int_eq(s21_round(a, NULL), S21_CALC_ERROR);
}
END_TEST

START_TEST(round_early_no_scale) {
  s21_decimal v = dec_u(123u, 0, 0, 0, 0);
  s21_decimal r;
  ck_assert_int_eq(s21_round(v, &r), S21_OK);
  ck_assert_int_eq(s21_get_scale(&r), 0);
  ck_assert_int_eq(r.bits[0], 123);
  ck_assert_int_eq(r.bits[1], 0);
  ck_assert_int_eq(r.bits[2], 0);
}
END_TEST

Suite *suite_round(void) {
  Suite *s = suite_create("s21_round");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, rd_01_pos_down);
  tcase_add_test(tc, rd_02_pos_up);
  tcase_add_test(tc, rd_03_pos_half);
  tcase_add_test(tc, rd_04_neg_half);
  tcase_add_test(tc, rd_05_neg_up);
  tcase_add_test(tc, rd_06_neg_down);
  tcase_add_test(tc, rd_07_zero);
  tcase_add_test(tc, rd_08_int);
  tcase_add_test(tc, rd_09_tiny_pos);
  tcase_add_test(tc, rd_10_tiny_neg);
  tcase_add_test(tc, rd_11_half_away);
  tcase_add_test(tc, rd_12_null_out);
  tcase_add_test(tc, round_early_no_scale);
  suite_add_tcase(s, tc);
  return s;
}
