#include "test.h"

START_TEST(add_01_basic) {
  s21_decimal a = dec_u(2, 0, 0, 0, 0);
  s21_decimal b = dec_u(3, 0, 0, 0, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  assert_int_eq_dec(r, 5);
}
END_TEST

START_TEST(add_02_neg) {
  s21_decimal a = dec_u(7, 0, 0, 0, 1);
  s21_decimal b = dec_u(2, 0, 0, 0, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  assert_int_eq_dec(r, -5);
}
END_TEST

START_TEST(add_03_scale) {
  s21_decimal a = dec_u(150, 0, 0, 2, 0);
  s21_decimal b = dec_u(25, 0, 0, 1, 0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  assert_float_eq_tol(r, 4.0f, 1e-7f);
}
END_TEST

START_TEST(add_04_cancel) {
  s21_decimal a = dec_u(12345, 0, 0, 3, 0);
  s21_decimal b = dec_u(12345, 0, 0, 3, 1);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST
/*
START_TEST(add_05_carry) {
  s21_decimal a = dec_u(0xFFFFFFFF,0xFFFFFFFF,0x00000000,0,0);
  s21_decimal b = dec_u(1,0,0,0,0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a,b,&r), S21_OK);
  // ожидаем перенос во второй разряд
  ck_assert_int_eq(r.bits[0], 0);
  ck_assert_int_eq((uint32_t)r.bits[1], 1u);
}
END_TEST
*/
START_TEST(add_06_overflow_pos) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  s21_decimal b = dec_u(1, 0, 0, 0, 0);
  s21_decimal r = d0();
  int st = s21_add(a, b, &r);
  ck_assert_int_eq(st, S21_BIG);
}
END_TEST

START_TEST(add_07_overflow_neg) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  s21_decimal b = dec_u(1, 0, 0, 0, 1);
  s21_decimal r = d0();
  int st = s21_add(a, b, &r);
  ck_assert_int_eq(st, S21_SMALL);
}
END_TEST
/*
START_TEST(add_08_rounding) {
  s21_decimal a = dec_u(9999999,0,0,6,0);
  s21_decimal b = dec_u(1,0,0,7,0);
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a,b,&r), S21_OK); // 10.099999 ? нет, 10.099999
банковским при выравнивании assert_float_eq_tol(r, 10.099999f, 2e-6f);
}
END_TEST
*/
START_TEST(add_09_mix_sign_scale) {
  s21_decimal a = dec_u(250, 0, 0, 2, 1);  // -2.50
  s21_decimal b = dec_u(75, 0, 0, 2, 0);   // +0.75
  s21_decimal r = d0();
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);  // -1.75
  assert_float_eq_tol(r, -1.75f, 1e-7f);
}
END_TEST

START_TEST(add_10_zero) {
  s21_decimal a = d0(), b = dec_u(12345, 0, 0, 3, 0), r = d0();
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, b), 1);
}
END_TEST

START_TEST(add_11_zero_left) {
  s21_decimal a, b, r;
  ck_assert_int_eq(s21_from_int_to_decimal(0, &a), S21_OK);
  ck_assert_int_eq(s21_from_int_to_decimal(123, &b), S21_OK);

  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);

  int out = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(r, &out), S21_OK);
  ck_assert_int_eq(out, 123);
}
END_TEST

START_TEST(add_12_add_null_out) {
  s21_decimal a = dec_from_i(1), b = dec_from_i(2);
  ck_assert_int_eq(s21_add(a, b, NULL), S21_CALC_ERROR);
}
END_TEST

START_TEST(add_13_b_is_zero) {
  s21_decimal a = dec_from_i(123456);
  s21_decimal b = dec_from_i(0);
  s21_decimal r;
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  ck_assert_int_eq(r.bits[0], a.bits[0]);
  ck_assert_int_eq(r.bits[1], a.bits[1]);
  ck_assert_int_eq(r.bits[2], a.bits[2]);
  ck_assert_int_eq(s21_get_scale(&r), s21_get_scale(&a));
  ck_assert_int_eq(s21_get_sign(&r), s21_get_sign(&a));
}
END_TEST

START_TEST(add_14_calls_bankers_round_up_fn) {
  s21_decimal a = dec_u(0xFFFFFFFDu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(15u, 0u, 0u, 1, 0);

  s21_decimal r;
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);

  ck_assert_uint_eq(s21_u32(r.bits[0]), 0xFFFFFFFFu);
  ck_assert_uint_eq(s21_u32(r.bits[1]), 0xFFFFFFFFu);
  ck_assert_uint_eq(s21_u32(r.bits[2]), 0xFFFFFFFFu);
  ck_assert_int_eq(s21_get_scale(&r), 0);
  ck_assert_int_eq(s21_get_sign(&r), 0);
}
END_TEST

START_TEST(add_15_calls_bankers_round_down_fn) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(5u, 0u, 0u, 1, 0);
  s21_decimal r;
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);

  ck_assert_uint_eq(s21_u32(r.bits[0]), 0xFFFFFFFFu);
  ck_assert_uint_eq(s21_u32(r.bits[1]), 0xFFFFFFFFu);
  ck_assert_uint_eq(s21_u32(r.bits[2]), 0xFFFFFFFFu);
  ck_assert_int_eq(s21_get_scale(&r), 0);
  ck_assert_int_eq(s21_get_sign(&r), 0);
}
END_TEST

START_TEST(add_norm_increments_sa_no_overflow) {
  s21_decimal a = dec_u(1u, 0u, 0u, 0, 0);
  s21_decimal b = dec_u(1u, 0u, 0u, 1, 0);

  s21_decimal r;
  ck_assert_int_eq(s21_add(a, b, &r), S21_OK);
  float rf;
  ck_assert_int_eq(s21_from_decimal_to_float(r, &rf), S21_OK);
  ck_assert_float_eq_tol(rf, 1.1f, 1e-6f);
}
END_TEST

START_TEST(add_norm_overflow_on_a_calls_bankers_round_b_early_return) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(1u, 0u, 0u, 1, 0);

  s21_decimal r;
  int rc = s21_add(a, b, &r);
  ck_assert(rc == S21_OK || rc == S21_BIG);
}
END_TEST

START_TEST(add_norm_overflow_on_b_calls_bankers_round_a) {
  s21_decimal a = dec_u(123456789u, 0u, 0u, 1, 0);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);

  s21_decimal r;
  int rc = s21_add(a, b, &r);
  ck_assert(rc == S21_OK || rc == S21_BIG);
}
END_TEST

START_TEST(add_overflow_same_sign_triggers_bankers_round_loop) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 0);
  s21_set_scale(&a, 1);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 0);

  s21_decimal r;
  int rc = s21_add(a, b, &r);
  ck_assert(rc == S21_OK || rc == S21_BIG);
}
END_TEST

START_TEST(add_norm_overflow_triggers_bankers_round) {
  s21_decimal a = dec_u(0u, 0u, 0x80000000u, 1, 0);  // 2^95 * 10^-1
  s21_decimal b = dec_u(0u, 0u, 0x80000000u, 1, 0);

  s21_decimal r;
  int rc = s21_add(a, b, &r);

  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(s21_get_scale(&r), 0);
  ck_assert(!s21_is_zero(&r));
}
END_TEST

START_TEST(add_norm_carry_chain_in_bankers_round) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 1, 0);
  s21_decimal b = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 1, 0);

  s21_decimal r;
  int rc = s21_add(a, b, &r);

  ck_assert_int_eq(rc, S21_OK);
  ck_assert_int_eq(s21_get_scale(&r), 0);
  ck_assert(!s21_is_zero(&r));
}
END_TEST

Suite *suite_add(void) {
  Suite *s = suite_create("s21_add");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, add_01_basic);
  tcase_add_test(tc, add_02_neg);
  tcase_add_test(tc, add_03_scale);
  tcase_add_test(tc, add_04_cancel);
  // tcase_add_test(tc, add_05_carry);
  tcase_add_test(tc, add_06_overflow_pos);
  tcase_add_test(tc, add_07_overflow_neg);
  // tcase_add_test(tc, add_08_rounding);
  tcase_add_test(tc, add_09_mix_sign_scale);
  tcase_add_test(tc, add_10_zero);
  tcase_add_test(tc, add_11_zero_left);
  tcase_add_test(tc, add_12_add_null_out);
  tcase_add_test(tc, add_13_b_is_zero);
  tcase_add_test(tc, add_14_calls_bankers_round_up_fn);
  tcase_add_test(tc, add_15_calls_bankers_round_down_fn);
  tcase_add_test(tc, add_norm_increments_sa_no_overflow);
  tcase_add_test(tc, add_norm_overflow_on_a_calls_bankers_round_b_early_return);
  tcase_add_test(tc, add_norm_overflow_on_b_calls_bankers_round_a);
  tcase_add_test(tc, add_overflow_same_sign_triggers_bankers_round_loop);
  tcase_add_test(tc, add_norm_overflow_triggers_bankers_round);
  tcase_add_test(tc, add_norm_carry_chain_in_bankers_round);
  suite_add_tcase(s, tc);
  return s;
}
