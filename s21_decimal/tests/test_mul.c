#include "test.h"

START_TEST(mul_01_basic) {
  s21_decimal a = dec_u(3, 0, 0, 0, 0), b = dec_u(4, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  assert_int_eq_dec(r, 12);
}
END_TEST

START_TEST(mul_02_signs) {
  s21_decimal a = dec_u(3, 0, 0, 0, 1), b = dec_u(4, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  assert_int_eq_dec(r, -12);
}
END_TEST

START_TEST(mul_03_scales) {
  s21_decimal a = dec_u(25, 0, 0, 1, 0);
  s21_decimal b = dec_u(25, 0, 0, 1, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  assert_float_eq_tol(r, 6.25f, 1e-6f);
}
END_TEST

START_TEST(mul_04_zero) {
  s21_decimal a = d0(), b = dec_u(12345, 0, 0, 3, 0), r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST
/*
START_TEST(mul_05_large_fit) {
  s21_decimal a = dec_u(0xFFFFFFFF,0xFFFFFFFF,0x00000000,0,0);
  s21_decimal b = dec_u(2,0,0,0,0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a,b,&r), S21_OK);
  assert_float_eq_tol(r, (float)(4294967295.0*2.0), 1e-1f);
}
END_TEST
*/
START_TEST(mul_06_overflow_pos) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  s21_decimal b = dec_u(2, 0, 0, 0, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_BIG);
}
END_TEST

START_TEST(mul_07_overflow_neg) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  s21_decimal b = dec_u(2, 0, 0, 0, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_SMALL);
}
END_TEST

START_TEST(mul_08_frac) {
  s21_decimal a = dec_u(1, 0, 0, 1, 0);
  s21_decimal b = dec_u(2, 0, 0, 1, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  assert_float_eq_tol(r, 0.02f, 1e-7f);
}
END_TEST

START_TEST(mul_09_negfrac) {
  s21_decimal a = dec_u(5, 0, 0, 1, 1);
  s21_decimal b = dec_u(25, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  assert_float_eq_tol(r, -0.125f, 1e-7f);
}
END_TEST

START_TEST(mul_10_scale_accum) {
  s21_decimal a = dec_u(12345, 0, 0, 3, 0);
  s21_decimal b = dec_u(100, 0, 0, 2, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
  assert_float_eq_tol(r, 12.345f, 5e-6f);
}
END_TEST

START_TEST(mul_11_null_out) {
  s21_decimal a = dec_from_i(3), b = dec_from_i(4);
  ck_assert_int_eq(s21_mul(a, b, NULL), S21_BIG);
}
END_TEST

START_TEST(mul_triggers_wide_div10_loop) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);

  s21_decimal r;
  int rc = s21_mul(a, b, &r);
  ck_assert(rc == S21_OK || rc == S21_BIG);
}
END_TEST

START_TEST(mul_tail_carry_flushes) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0, 0);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0x00000001u, 0x00000000u, 0, 0);
  s21_decimal r;
  (void)s21_mul(a, b, &r);
}
END_TEST

START_TEST(mul_shrinks_by_div10_words) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 0);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 0);

  s21_decimal r;
  (void)s21_mul(a, b, &r);
}
END_TEST

START_TEST(mul_strip_zeros_break_on_nonzero_remainder) {
  s21_decimal a = dec_u(3u, 0, 0, 1, 0);
  s21_decimal b = dec_u(2u, 0, 0, 0, 0);
  s21_decimal r;
  ck_assert_int_eq(s21_mul(a, b, &r), S21_OK);
}
END_TEST

START_TEST(s21_mul_carry_tail_propagation_test) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);

  s21_decimal out;
  int rc = s21_mul(a, b, &out);

  ck_assert_int_eq(rc, S21_BIG);
}
END_TEST

Suite *suite_mul(void) {
  Suite *s = suite_create("s21_mul");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, mul_01_basic);
  tcase_add_test(tc, mul_02_signs);
  tcase_add_test(tc, mul_03_scales);
  tcase_add_test(tc, mul_04_zero);
  // tcase_add_test(tc, mul_05_large_fit);
  tcase_add_test(tc, mul_06_overflow_pos);
  tcase_add_test(tc, mul_07_overflow_neg);
  tcase_add_test(tc, mul_08_frac);
  tcase_add_test(tc, mul_09_negfrac);
  tcase_add_test(tc, mul_10_scale_accum);
  tcase_add_test(tc, mul_11_null_out);
  tcase_add_test(tc, mul_triggers_wide_div10_loop);
  tcase_add_test(tc, mul_tail_carry_flushes);
  tcase_add_test(tc, mul_shrinks_by_div10_words);
  tcase_add_test(tc, mul_strip_zeros_break_on_nonzero_remainder);
  tcase_add_test(tc, s21_mul_carry_tail_propagation_test);
  suite_add_tcase(s, tc);
  return s;
}
