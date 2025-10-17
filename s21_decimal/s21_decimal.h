#ifndef S21_DECIMAL_H_
#define S21_DECIMAL_H_

#include <stdint.h>

typedef struct {
  int bits[4];
} s21_decimal;

#define S21_SCALE_MASK (0x00FF0000u)
#define S21_SIGN_MASK (0x80000000u)

#define S21_SCALE_MIN 0
#define S21_SCALE_MAX 28

#define S21_OK 0
#define S21_BIG 1
#define S21_SMALL 2
#define S21_DIV_BY_ZERO 3

#define S21_CONVERT_ERROR 1
#define S21_CALC_ERROR 1

static inline uint32_t s21_u32(const int x) {
  return (uint32_t)(unsigned int)x;
}
static inline int s21_i32u(uint32_t x) { return (int)(unsigned int)x; }

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

int s21_get_scale(const s21_decimal *v);
void s21_set_scale(s21_decimal *v, int scale);
int s21_get_sign(const s21_decimal *v);
void s21_set_sign(s21_decimal *v, int sign);
void s21_set_zero(s21_decimal *v);
int s21_is_zero(const s21_decimal *v);

#endif
