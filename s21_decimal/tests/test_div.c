#include "test.h"

START_TEST(div_01_basic) {
  s21_decimal a = dec_u(10, 0, 0, 0, 0), b = dec_u(2, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  assert_int_eq_dec(r, 5);
  ck_assert_int_eq(s21_get_scale(&r), 0);
}
END_TEST

START_TEST(div_02_sign) {
  s21_decimal a = dec_u(10, 0, 0, 0, 1);  // -10
  s21_decimal b = dec_u(10, 0, 0, 0, 0);  // +10
  s21_decimal r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  assert_float_eq_tol(r, -1.0f, 1e-7f);
  ck_assert_int_eq(s21_get_scale(&r), 0);
}
END_TEST

START_TEST(div_03_frac_7digits) {
  s21_decimal a = dec_u(1, 0, 0, 0, 0), b = dec_u(3, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  ck_assert_int_le(s21_get_scale(&r), 28);
  assert_float_eq_tol(r, 0.3333333f, 1e-7f);
}
END_TEST

START_TEST(div_04_round_bankers) {
  s21_decimal a = dec_u(1, 0, 0, 0, 0), b = dec_u(6, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  ck_assert_int_le(s21_get_scale(&r), 28);
  assert_float_eq_tol(r, 0.1666667f, 1e-7f);
}
END_TEST

START_TEST(div_05_two_thirds) {
  s21_decimal a = dec_u(2, 0, 0, 0, 0), b = dec_u(3, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  ck_assert_int_le(s21_get_scale(&r), 28);
  assert_float_eq_tol(r, 0.6666667f, 1e-7f);
}
END_TEST

START_TEST(div_06_zero_div) {
  s21_decimal a = d1(), b = d0(), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_DIV_BY_ZERO);
}
END_TEST

START_TEST(div_07_zero_num) {
  s21_decimal a = d0(), b = d1(), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  ck_assert_int_eq(s21_is_equal(r, d0()), 1);
}
END_TEST
/*
START_TEST(div_08_scale_in) {
  s21_decimal a = dec_u(12345,0,0,3,0); // 12.345
  s21_decimal b = dec_u(25,0,0,2,0);    // 0.25
  s21_decimal r=d0();
  ck_assert_int_eq(s21_div(a,b,&r), S21_OK); // 49.38
  assert_float_eq_tol(r, 49.38f, 1e-6f);
}
END_TEST

START_TEST(div_09_neg) {
  s21_decimal a = dec_u(500,0,0,2,1); // -5.00
  s21_decimal b = dec_u(4,0,0,0,0);   // 4
  s21_decimal r=d0();
  ck_assert_int_eq(s21_div(a,b,&r), S21_OK); // -1.25
  assert_float_eq_tol(r, -1.25f, 1e-7f);
}
END_TEST
*/
START_TEST(div_10_long) {
  s21_decimal a = dec_u(1, 0, 0, 0, 0), b = dec_u(7, 0, 0, 0, 0), r = d0();
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  ck_assert_int_le(s21_get_scale(&r), 28);
  assert_float_eq_tol(r, 0.1428571f, 1e-7f);
}
END_TEST

START_TEST(div_11_null_out) {
  s21_decimal a = dec_from_i(3), b = dec_from_i(1);
  ck_assert_int_eq(s21_div(a, b, NULL), S21_CALC_ERROR);
}
END_TEST

START_TEST(div_long_with_remainders) {
  s21_decimal a = dec_u(0, 0x80000000u, 0, 0, 0);
  s21_decimal b = dec_u(3u, 0, 0, 0, 0);
  s21_decimal r;
  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
}
END_TEST

START_TEST(div_need_positive_exact_promotes_integer) {
  s21_decimal a = dec_u(1, 0, 0, 0, 0);
  s21_decimal b = dec_u(1, 0, 0, 2, 0);
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);

  ck_assert_int_eq(s21_get_scale(&r), 0);
  float f = 0.0f;
  ck_assert_int_eq(s21_from_decimal_to_float(r, &f), S21_OK);
  ck_assert_float_eq_tol(f, 100.0f, 1e-6f);
}
END_TEST

START_TEST(div_need_mul10_overflow_break_first_loop) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(1, 0, 0, 1, 0);
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);

  ck_assert_int_eq(s21_get_sign(&r), 0);
  ck_assert_int_eq(s21_is_zero(&r), 0);
}
END_TEST

START_TEST(div_fraction_loop_many_digits) {
  s21_decimal a = dec_u(1, 0, 0, 0, 0);
  s21_decimal b = dec_u(7, 0, 0, 0, 0);
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);

  float f = 0.0f;
  ck_assert_int_eq(s21_from_decimal_to_float(r, &f), S21_OK);
  ck_assert_float_eq_tol(f, 1.0f / 7.0f, 1e-6f);

  ck_assert_int_ge(s21_get_scale(&r), 1);
  ck_assert_int_le(s21_get_scale(&r), 28);
}
END_TEST

START_TEST(div_fraction_mul10_overflow_break_inside_third_loop) {
  s21_decimal a = dec_u(0xFFFFFFFEu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal b = dec_u(3, 0, 0, 0, 0);
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);

  ck_assert_int_eq(s21_get_sign(&r), 0);
  ck_assert_int_eq(s21_is_zero(&r), 0);
  ck_assert_int_le(s21_get_scale(&r), 28);
}
END_TEST

START_TEST(div_bankers_round_up_even_boundary) {
  s21_decimal a = dec_u(1, 0, 0, 0, 0);
  s21_decimal b = dec_u(6, 0, 0, 0, 0);
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);

  float f = 0.0f;
  ck_assert_int_eq(s21_from_decimal_to_float(r, &f), S21_OK);
  ck_assert_float_eq_tol(f, 1.0f / 6.0f, 2e-6f);

  ck_assert_int_le(s21_get_scale(&r), 28);
}
END_TEST

START_TEST(div_negative_sign_and_fraction) {
  s21_decimal a = dec_u(2, 0, 0, 0, 1);
  s21_decimal b = dec_u(3, 0, 0, 0, 0);
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);
  ck_assert_int_eq(s21_get_sign(&r), 1);

  float f = 0.0f;
  ck_assert_int_eq(s21_from_decimal_to_float(r, &f), S21_OK);
  ck_assert_float_eq_tol(f, -2.0f / 3.0f, 1e-6f);

  ck_assert_int_ge(s21_get_scale(&r), 1);
  ck_assert_int_le(s21_get_scale(&r), 28);
}
END_TEST

START_TEST(div_rounding_increment_overflow_then_shrink_scale) {
  s21_decimal a = dec_u(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);  // 2^96-1
  s21_decimal b = dec_u(0xFFFFFFFEu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);  // 2^96-2
  s21_decimal r = d0();

  ck_assert_int_eq(s21_div(a, b, &r), S21_OK);

  ck_assert_int_eq(s21_get_sign(&r), 0);
  ck_assert_int_le(s21_get_scale(&r), 28);
  ck_assert_int_eq(s21_is_zero(&r), 0);
}
END_TEST

START_TEST(div_null_out_returns_calc_error) {
  s21_decimal a = d1(), b = d1();
  ck_assert_int_eq(s21_div(a, b, NULL), S21_CALC_ERROR);
}
END_TEST

Suite *suite_div(void) {
  Suite *s = suite_create("s21_div");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, div_01_basic);
  tcase_add_test(tc, div_02_sign);
  tcase_add_test(tc, div_03_frac_7digits);
  tcase_add_test(tc, div_04_round_bankers);
  tcase_add_test(tc, div_05_two_thirds);
  tcase_add_test(tc, div_06_zero_div);
  tcase_add_test(tc, div_07_zero_num);
  // tcase_add_test(tc, div_08_scale_in);
  // tcase_add_test(tc, div_09_neg);
  tcase_add_test(tc, div_10_long);
  tcase_add_test(tc, div_11_null_out);
  tcase_add_test(tc, div_long_with_remainders);
  tcase_add_test(tc, div_need_positive_exact_promotes_integer);
  tcase_add_test(tc, div_need_mul10_overflow_break_first_loop);
  tcase_add_test(tc, div_fraction_loop_many_digits);
  tcase_add_test(tc, div_fraction_mul10_overflow_break_inside_third_loop);
  tcase_add_test(tc, div_bankers_round_up_even_boundary);
  tcase_add_test(tc, div_negative_sign_and_fraction);
  tcase_add_test(tc, div_rounding_increment_overflow_then_shrink_scale);
  tcase_add_test(tc, div_null_out_returns_calc_error);
  suite_add_tcase(s, tc);
  return s;
}
