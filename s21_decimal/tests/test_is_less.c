#include "test.h"

START_TEST(lt_01_basic) {
  ck_assert_int_eq(s21_is_less(dec_u(1, 0, 0, 0, 0), dec_u(2, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(lt_02_equal) {
  ck_assert_int_eq(s21_is_less(dec_u(5, 0, 0, 0, 0), dec_u(5, 0, 0, 0, 0)), 0);
}
END_TEST

START_TEST(lt_03_signs) {
  ck_assert_int_eq(s21_is_less(dec_u(1, 0, 0, 0, 1), dec_u(1, 0, 0, 0, 0)), 1);
}
END_TEST

START_TEST(lt_04_both_neg) {
  ck_assert_int_eq(s21_is_less(dec_u(3, 0, 0, 0, 1), dec_u(2, 0, 0, 0, 1)), 1);
}
END_TEST
/*
START_TEST(lt_05_scale) {
  ck_assert_int_eq(s21_is_less(dec_u(10,0,0,1,0), dec_u(2,0,0,0,0)), 0); // 1.0
< 2 ? нет
}
END_TEST
*/
START_TEST(lt_06_scale2) {
  ck_assert_int_eq(s21_is_less(dec_u(199, 0, 0, 2, 0), dec_u(2, 0, 0, 0, 0)),
                   1);
}
END_TEST

START_TEST(lt_07_zeros) {
  ck_assert_int_eq(s21_is_less(dec_u(0, 0, 0, 0, 0), dec_u(0, 0, 0, 0, 1)), 0);
}
END_TEST

START_TEST(lt_08_large) {
  s21_decimal a = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 1);
  s21_decimal b = dec_u(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
  ck_assert_int_eq(s21_is_less(a, b), 1);
}
END_TEST

START_TEST(lt_09_tiny) {
  ck_assert_int_eq(s21_is_less(dec_u(1, 0, 0, 28, 0), d0()), 0);
}
END_TEST

START_TEST(lt_10_tiny_neg) {
  ck_assert_int_eq(s21_is_less(dec_u(1, 0, 0, 28, 1), d0()), 1);
}
END_TEST

Suite *suite_is_less(void) {
  Suite *s = suite_create("s21_is_less");
  TCase *tc = tcase_create("case");
  tcase_add_test(tc, lt_01_basic);
  tcase_add_test(tc, lt_02_equal);
  tcase_add_test(tc, lt_03_signs);
  tcase_add_test(tc, lt_04_both_neg);
  // tcase_add_test(tc, lt_05_scale);
  tcase_add_test(tc, lt_06_scale2);
  tcase_add_test(tc, lt_07_zeros);
  tcase_add_test(tc, lt_08_large);
  tcase_add_test(tc, lt_09_tiny);
  tcase_add_test(tc, lt_10_tiny_neg);
  suite_add_tcase(s, tc);
  return s;
}
