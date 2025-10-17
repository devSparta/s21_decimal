#ifndef TEST_H_
#define TEST_H_

#include <check.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/s21_decimal.h"

static inline s21_decimal dec_u(uint32_t w0, uint32_t w1, uint32_t w2,
                                int scale, int sign) {
  s21_decimal d = {{(int)w0, (int)w1, (int)w2, 0}};
  uint32_t h = ((uint32_t)scale << 16) | (sign ? 0x80000000u : 0u);
  d.bits[3] = (int)h;
  return d;
}

static inline s21_decimal dec_i(int lo, int mid, int hi, int scale, int sign) {
  return dec_u((uint32_t)lo, (uint32_t)mid, (uint32_t)hi, scale, sign);
}

static inline s21_decimal dec_from_i(int x) {
  s21_decimal d;
  s21_from_int_to_decimal(x, &d);
  return d;
}

static inline s21_decimal d0(void) { return dec_u(0, 0, 0, 0, 0); }
static inline s21_decimal d1(void) { return dec_u(1, 0, 0, 0, 0); }
static inline s21_decimal d1neg(void) { return dec_u(1, 0, 0, 0, 1); }

static inline void assert_float_eq_tol(s21_decimal v, float expected,
                                       float tol) {
  float got = 0.0f;
  ck_assert_int_eq(s21_from_decimal_to_float(v, &got), S21_OK);
  ck_assert_msg(fabsf(got - expected) <= tol,
                "float got=%.9g exp=%.9g (tol=%.1e)", got, expected, tol);
}

static inline void assert_int_eq_dec(s21_decimal v, int expected) {
  int out = 0;
  int st = s21_from_decimal_to_int(v, &out);
  ck_assert_msg(st == S21_OK, "from_decimal_to_int status=%d", st);
  ck_assert_int_eq(out, expected);
}

static inline void assert_bits_eq(s21_decimal a, s21_decimal b) {
  ck_assert_int_eq(a.bits[0], b.bits[0]);
  ck_assert_int_eq(a.bits[1], b.bits[1]);
  ck_assert_int_eq(a.bits[2], b.bits[2]);
  ck_assert_int_eq(a.bits[3], b.bits[3]);
}

Suite *suite_is_equal(void);
Suite *suite_is_not_equal(void);
Suite *suite_is_less(void);
Suite *suite_is_less_or_equal(void);
Suite *suite_is_greater(void);
Suite *suite_is_greater_or_equal(void);

Suite *suite_add(void);
Suite *suite_sub(void);
Suite *suite_mul(void);
Suite *suite_div(void);

Suite *suite_from_int_to_decimal(void);
Suite *suite_from_float_to_decimal(void);
Suite *suite_from_decimal_to_int(void);
Suite *suite_from_decimal_to_float(void);

Suite *suite_truncate(void);
Suite *suite_floor(void);
Suite *suite_round(void);
Suite *suite_negate(void);

#endif
