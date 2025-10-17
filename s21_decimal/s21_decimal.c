#include "s21_decimal.h"

#include <limits.h>
#include <math.h>
#include <string.h>

static int mul10_96(int x[3]);
static uint32_t div10_96(int x[3]);
static int bankers_round_10(s21_decimal *v);
static int cmp_mag_96(const int a[3], const int b[3]);
static int add_mag_96(const int a[3], const int b[3], int r[3]);
static void sub_mag_96(const int a[3], const int b[3], int r[3]);
static void normalize_scales(s21_decimal *a, s21_decimal *b);
static void mul96x96_u32(const int a[3], const int b[3], uint32_t out[6]);
static uint32_t div10_u32_words(uint32_t x[6]);
static int fits96_u32(const uint32_t w[6]);
static void div96by96(const int a[3], const int b[3], int q[3], int r[3]);
static void dec_strip_trailing_zeros(s21_decimal *v, int min_scale);

int s21_get_scale(const s21_decimal *v) {
  return (int)((s21_u32(v->bits[3]) & S21_SCALE_MASK) >> 16);
}
void s21_set_scale(s21_decimal *v, int scale) {
  uint32_t h = s21_u32(v->bits[3]);
  h = (h & S21_SIGN_MASK) | ((uint32_t)scale << 16);
  v->bits[3] = s21_i32u(h);
}
int s21_get_sign(const s21_decimal *v) {
  return (s21_u32(v->bits[3]) & S21_SIGN_MASK) != 0u;
}
void s21_set_sign(s21_decimal *v, int sign) {
  uint32_t h = s21_u32(v->bits[3]);
  h = (h & S21_SCALE_MASK) | (sign ? S21_SIGN_MASK : 0u);
  v->bits[3] = s21_i32u(h);
}
void s21_set_zero(s21_decimal *v) {
  v->bits[0] = v->bits[1] = v->bits[2] = v->bits[3] = 0;
}
int s21_is_zero(const s21_decimal *v) {
  return v->bits[0] == 0 && v->bits[1] == 0 && v->bits[2] == 0;
}

static void pow10_96(int n, int out[3]) {
  out[0] = 1;
  out[1] = 0;
  out[2] = 0;
  for (int i = 0; i < n; ++i) (void)mul10_96(out);
}

static int mul10_96(int x[3]) {
  uint64_t a = (uint64_t)s21_u32(x[0]) * 10ull;
  uint64_t b = (uint64_t)s21_u32(x[1]) * 10ull + (a >> 32);
  uint64_t c = (uint64_t)s21_u32(x[2]) * 10ull + (b >> 32);
  if (c >> 32) return 1;
  x[0] = s21_i32u((uint32_t)a);
  x[1] = s21_i32u((uint32_t)b);
  x[2] = s21_i32u((uint32_t)c);
  return 0;
}

static uint32_t div10_96(int x[3]) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t cur = (rem << 32) | s21_u32(x[i]);
    uint32_t q = (uint32_t)(cur / 10ull);
    rem = cur % 10ull;
    x[i] = s21_i32u(q);
  }
  return (uint32_t)rem;
}

static int bankers_round_10(s21_decimal *v) {
  int sc = s21_get_scale(v);
  if (sc <= 0) {
    return S21_OK;
  }

  int tmp[3] = {v->bits[0], v->bits[1], v->bits[2]};
  uint32_t rem = div10_96(tmp);

  int up = 0;
  if (rem > 5) {
    up = 1;
  } else if (rem == 5) {
    int probe[3] = {tmp[0], tmp[1], tmp[2]};
    uint32_t last = div10_96(probe);
    if (last & 1u) up = 1;
  }

  v->bits[0] = tmp[0];
  v->bits[1] = tmp[1];
  v->bits[2] = tmp[2];
  s21_set_scale(v, sc - 1);

  if (up) {
    uint64_t s = (uint64_t)s21_u32(v->bits[0]) + 1ull;
    v->bits[0] = s21_i32u((uint32_t)s);
    uint64_t c = s >> 32;
    if (c) {
      s = (uint64_t)s21_u32(v->bits[1]) + c;
      v->bits[1] = s21_i32u((uint32_t)s);
      c = s >> 32;
      if (c) {
        s = (uint64_t)s21_u32(v->bits[2]) + c;
        v->bits[2] = s21_i32u((uint32_t)s);
        if (s >> 32) {
          return S21_BIG;
        }
      }
    }
  }
  return S21_OK;
}

static int cmp_mag_96(const int a[3], const int b[3]) {
  uint32_t a2 = s21_u32(a[2]), b2 = s21_u32(b[2]);
  if (a2 != b2) {
    return (a2 < b2) ? -1 : 1;
  }
  uint32_t a1 = s21_u32(a[1]), b1 = s21_u32(b[1]);
  if (a1 != b1) {
    return (a1 < b1) ? -1 : 1;
  }
  uint32_t a0 = s21_u32(a[0]), b0 = s21_u32(b[0]);
  if (a0 != b0) {
    return (a0 < b0) ? -1 : 1;
  }
  return 0;
}

static int add_mag_96(const int a[3], const int b[3], int r[3]) {
  uint64_t s = (uint64_t)s21_u32(a[0]) + s21_u32(b[0]);
  uint32_t r0 = (uint32_t)s;
  uint64_t c = s >> 32;
  s = (uint64_t)s21_u32(a[1]) + s21_u32(b[1]) + c;
  uint32_t r1 = (uint32_t)s;
  c = s >> 32;
  s = (uint64_t)s21_u32(a[2]) + s21_u32(b[2]) + c;
  uint32_t r2 = (uint32_t)s;
  c = s >> 32;
  r[0] = s21_i32u(r0);
  r[1] = s21_i32u(r1);
  r[2] = s21_i32u(r2);
  return c != 0;
}

static void sub_mag_96(const int a[3], const int b[3], int r[3]) {
  uint64_t d = (uint64_t)s21_u32(a[0]) - s21_u32(b[0]);
  uint32_t rr0 = (uint32_t)d;
  uint64_t br = (d >> 63) & 1ull;
  d = (uint64_t)s21_u32(a[1]) - s21_u32(b[1]) - br;
  uint32_t rr1 = (uint32_t)d;
  br = (d >> 63) & 1ull;
  d = (uint64_t)s21_u32(a[2]) - s21_u32(b[2]) - br;
  uint32_t rr2 = (uint32_t)d;
  r[0] = s21_i32u(rr0);
  r[1] = s21_i32u(rr1);
  r[2] = s21_i32u(rr2);
}

static void normalize_scales(s21_decimal *a, s21_decimal *b) {
  int sa = s21_get_scale(a), sb = s21_get_scale(b);
  while (sa < sb) {
    if (mul10_96(a->bits)) {
      (void)bankers_round_10(b);
      --sb;
    } else {
      ++sa;
      s21_set_scale(a, sa);
    }
  }
  while (sb < sa) {
    if (mul10_96(b->bits)) {
      (void)bankers_round_10(a);
      --sa;
    } else {
      ++sb;
      s21_set_scale(b, sb);
    }
  }
}

static void mul96x96_u32(const int a[3], const int b[3], uint32_t out[6]) {
  for (int i = 0; i < 6; ++i) out[i] = 0;
  for (int i = 0; i < 3; ++i) {
    uint32_t ai = s21_u32(a[i]);
    uint64_t carry = 0;
    for (int j = 0; j < 3; ++j) {
      uint32_t bj = s21_u32(b[j]);
      uint64_t p = (uint64_t)ai * bj;
      uint64_t s = (uint64_t)out[i + j] + (uint32_t)p + carry;
      out[i + j] = (uint32_t)s;
      carry = (s >> 32) + (p >> 32);
    }
    int k = i + 3;
    while (carry && k < 6) {
      uint64_t s = (uint64_t)out[k] + (uint32_t)carry;
      out[k] = (uint32_t)s;
      carry = (carry >> 32) + (s >> 32);
      ++k;
    }
  }
}

static uint32_t div10_u32_words(uint32_t x[6]) {
  uint64_t rem = 0;
  for (int i = 5; i >= 0; --i) {
    uint64_t cur = (rem << 32) | x[i];
    uint32_t q = (uint32_t)(cur / 10ull);
    rem = cur % 10ull;
    x[i] = q;
  }
  return (uint32_t)rem;
}

static int fits96_u32(const uint32_t w[6]) { return (w[3] | w[4] | w[5]) == 0; }

static void div96by96(const int a[3], const int b[3], int q[3], int r[3]) {
  q[0] = q[1] = q[2] = 0;
  r[0] = r[1] = r[2] = 0;
  for (int bit = 95; bit >= 0; --bit) {
    uint32_t r2 = s21_u32(r[2]), r1 = s21_u32(r[1]), r0 = s21_u32(r[0]);
    uint32_t nr2 = (r2 << 1) | (r1 >> 31);
    uint32_t nr1 = (r1 << 1) | (r0 >> 31);
    uint32_t nr0 = (r0 << 1);
    int w = bit / 32, p = bit % 32;
    uint32_t abit = (s21_u32(a[w]) >> p) & 1u;
    nr0 |= abit;
    r[2] = s21_i32u(nr2);
    r[1] = s21_i32u(nr1);
    r[0] = s21_i32u(nr0);
    if (cmp_mag_96(r, b) >= 0) {
      int rr[3];
      sub_mag_96(r, b, rr);
      r[0] = rr[0];
      r[1] = rr[1];
      r[2] = rr[2];
      q[w] = s21_i32u(s21_u32(q[w]) | (1u << p));
    }
  }
}

static void dec_strip_trailing_zeros(s21_decimal *v, int min_scale) {
  int sc = s21_get_scale(v);
  while (sc > min_scale && !s21_is_zero(v)) {
    int tmp[3] = {v->bits[0], v->bits[1], v->bits[2]};
    uint32_t r = div10_96(tmp);
    if (r != 0) break;
    v->bits[0] = tmp[0];
    v->bits[1] = tmp[1];
    v->bits[2] = tmp[2];
    --sc;
    s21_set_scale(v, sc);
  }
}

static int cmp192(const uint32_t a[6], const uint32_t b[6]) {
  for (int i = 5; i >= 0; --i) {
    if (a[i] != b[i]) {
      return (a[i] < b[i]) ? -1 : 1;
    }
  }
  return 0;
}
int s21_compare(s21_decimal a, s21_decimal b) {
  if (s21_is_zero(&a) && s21_is_zero(&b)) {
    return 0;
  }

  int sa = s21_get_sign(&a), sb = s21_get_sign(&b);
  if (sa != sb) {
    return sa ? -1 : 1;
  }

  int ma[3] = {a.bits[0], a.bits[1], a.bits[2]};
  int mb[3] = {b.bits[0], b.bits[1], b.bits[2]};
  int pa[3], pb[3];
  pow10_96(s21_get_scale(&a), pa);
  pow10_96(s21_get_scale(&b), pb);

  uint32_t left[6], right[6];
  mul96x96_u32(ma, pb, left);
  mul96x96_u32(mb, pa, right);

  int cmp = cmp192(left, right);
  if (cmp == 0) {
    return 0;
  }
  return sa ? -cmp : cmp;
}
int s21_is_less(s21_decimal a, s21_decimal b) { return s21_compare(a, b) < 0; }
int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) <= 0;
}
int s21_is_greater(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) > 0;
}
int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  return s21_compare(a, b) >= 0;
}
int s21_is_equal(s21_decimal a, s21_decimal b) {
  if (s21_is_zero(&a) && s21_is_zero(&b)) {
    return 1;
  }

  return s21_compare(a, b) == 0;
}
int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  if (s21_is_zero(&a) && s21_is_zero(&b)) {
    return 0;
  }
  return s21_compare(a, b) != 0;
}

int s21_add(s21_decimal a, s21_decimal b, s21_decimal *res) {
  if (!res) {
    return S21_CALC_ERROR;
  }
  s21_set_zero(res);

  if (s21_is_zero(&a) && s21_is_zero(&b)) {
    return S21_OK;
  }
  if (s21_is_zero(&a)) {
    *res = b;
    return S21_OK;
  }
  if (s21_is_zero(&b)) {
    *res = a;
    return S21_OK;
  }

  normalize_scales(&a, &b);

  int sa = s21_get_sign(&a), sb = s21_get_sign(&b);
  int scale = s21_get_scale(&a);
  int rbits[3];

  if (sa == sb) {
    int overflow96 = add_mag_96(a.bits, b.bits, rbits);
    if (overflow96) {
      s21_decimal aa = a, bb = b;
      int sc = scale;
      do {
        if (sc == 0) {
          return sa ? S21_SMALL : S21_BIG;
        }

        if (bankers_round_10(&aa) != S21_OK) {
          return sa ? S21_SMALL : S21_BIG;
        }
        if (bankers_round_10(&bb) != S21_OK) {
          return sa ? S21_SMALL : S21_BIG;
        }
        --sc;
        overflow96 = add_mag_96(aa.bits, bb.bits, rbits);
      } while (overflow96);

      res->bits[0] = rbits[0];
      res->bits[1] = rbits[1];
      res->bits[2] = rbits[2];
      s21_set_scale(res, sc);
      s21_set_sign(res, sa);
      return S21_OK;
    } else {
      res->bits[0] = rbits[0];
      res->bits[1] = rbits[1];
      res->bits[2] = rbits[2];
      s21_set_scale(res, scale);
      s21_set_sign(res, sa);
      return S21_OK;
    }
  } else {
    int cmp = cmp_mag_96(a.bits, b.bits);
    if (cmp == 0) {
      s21_set_zero(res);
      return S21_OK;
    }

    if (cmp > 0) {
      sub_mag_96(a.bits, b.bits, rbits);
      s21_set_sign(res, sa);
    } else {
      sub_mag_96(b.bits, a.bits, rbits);
      s21_set_sign(res, sb);
    }
    res->bits[0] = rbits[0];
    res->bits[1] = rbits[1];
    res->bits[2] = rbits[2];
    s21_set_scale(res, scale);
    return S21_OK;
  }
}

int s21_sub(s21_decimal a, s21_decimal b, s21_decimal *res) {
  if (!res) {
    return S21_CALC_ERROR;
  }
  s21_set_sign(&b, !s21_get_sign(&b));
  return s21_add(a, b, res);
}

int s21_mul(s21_decimal a, s21_decimal b, s21_decimal *res) {
  if (!res) {
    return S21_CALC_ERROR;
  }
  s21_set_zero(res);
  if (s21_is_zero(&a) || s21_is_zero(&b)) {
    return S21_OK;
  }

  int sign = s21_get_sign(&a) ^ s21_get_sign(&b);
  int sc = s21_get_scale(&a) + s21_get_scale(&b);

  uint32_t wide[6];
  mul96x96_u32(a.bits, b.bits, wide);

  while (!fits96_u32(wide)) {
    if (sc == 0) {
      return sign ? S21_SMALL : S21_BIG;
    }
    uint32_t rem = div10_u32_words(wide);
    int up = (rem > 5) || (rem == 5 && (wide[0] & 1u));
    if (up) {
      uint64_t s = (uint64_t)wide[0] + 1ull;
      wide[0] = (uint32_t)s;
      uint32_t c = (uint32_t)(s >> 32);
      for (int i = 1; c && i < 6; ++i) {
        s = (uint64_t)wide[i] + c;
        wide[i] = (uint32_t)s;
        c = (uint32_t)(s >> 32);
      }
    }
    --sc;
  }

  res->bits[0] = (int)wide[0];
  res->bits[1] = (int)wide[1];
  res->bits[2] = (int)wide[2];
  s21_set_scale(res, sc);
  s21_set_sign(res, sign);
  dec_strip_trailing_zeros(res, 0);
  return S21_OK;
}

int s21_div(s21_decimal a, s21_decimal b, s21_decimal *res) {
  if (!res) return S21_CALC_ERROR;
  s21_set_zero(res);
  if (s21_is_zero(&b)) return S21_DIV_BY_ZERO;
  if (s21_is_zero(&a)) return S21_OK;

  const int SCALE_LIMIT = 28;

  int sign = s21_get_sign(&a) ^ s21_get_sign(&b);
  int sa = s21_get_scale(&a), sb = s21_get_scale(&b);

  int ma[3] = {a.bits[0], a.bits[1], a.bits[2]};
  int mb[3] = {b.bits[0], b.bits[1], b.bits[2]};
  int q[3] = {0, 0, 0}, r[3] = {0, 0, 0};

  div96by96(ma, mb, q, r);

  s21_decimal out = {{q[0], q[1], q[2], 0}};
  int scale = 0;

  int need = sb - sa;

  while (need > 0) {
    if (mul10_96(out.bits)) {
      break;
    }

    (void)mul10_96(r);
    int dq[3], rr[3];
    div96by96(r, mb, dq, rr);
    uint32_t digit = s21_u32(dq[0]);

    uint64_t s = (uint64_t)s21_u32(out.bits[0]) + digit;
    out.bits[0] = s21_i32u((uint32_t)s);
    uint64_t carry = s >> 32;
    if (carry) {
      s = (uint64_t)s21_u32(out.bits[1]) + carry;
      out.bits[1] = s21_i32u((uint32_t)s);
      carry = s >> 32;
      if (carry) {
        s = (uint64_t)s21_u32(out.bits[2]) + carry;
        out.bits[2] = s21_i32u((uint32_t)s);
        if (s >> 32) {
          break;
        }
      }
    }
    r[0] = rr[0];
    r[1] = rr[1];
    r[2] = rr[2];
    --need;
  }

  while (need > 0 && scale < SCALE_LIMIT) {
    (void)mul10_96(r);
    int dq[3], rr[3];
    div96by96(r, mb, dq, rr);
    uint32_t digit = s21_u32(dq[0]);

    if (mul10_96(out.bits)) {
      break;
    }
    uint64_t s = (uint64_t)s21_u32(out.bits[0]) + digit;
    out.bits[0] = s21_i32u((uint32_t)s);
    uint64_t carry = s >> 32;
    if (carry) {
      s = (uint64_t)s21_u32(out.bits[1]) + carry;
      out.bits[1] = s21_i32u((uint32_t)s);
      carry = s >> 32;
      if (carry) {
        s = (uint64_t)s21_u32(out.bits[2]) + carry;
        out.bits[2] = s21_i32u((uint32_t)s);
        if (s >> 32) break;
      }
    }
    r[0] = rr[0];
    r[1] = rr[1];
    r[2] = rr[2];
    ++scale;
    --need;
  }

  while ((r[0] | r[1] | r[2]) != 0 && scale < SCALE_LIMIT) {
    (void)mul10_96(r);
    int dq[3], rr[3];
    div96by96(r, mb, dq, rr);
    uint32_t digit = s21_u32(dq[0]);

    if (mul10_96(out.bits)) break;
    uint64_t s = (uint64_t)s21_u32(out.bits[0]) + digit;
    out.bits[0] = s21_i32u((uint32_t)s);
    uint64_t carry = s >> 32;
    if (carry) {
      s = (uint64_t)s21_u32(out.bits[1]) + carry;
      out.bits[1] = s21_i32u((uint32_t)s);
      carry = s >> 32;
      if (carry) {
        s = (uint64_t)s21_u32(out.bits[2]) + carry;
        out.bits[2] = s21_i32u((uint32_t)s);
        if (s >> 32) break;
      }
    }
    r[0] = rr[0];
    r[1] = rr[1];
    r[2] = rr[2];
    ++scale;
  }

  if ((r[0] | r[1] | r[2]) != 0 && scale > 0) {
    int r10[3] = {r[0], r[1], r[2]};
    (void)mul10_96(r10);
    int qn[3], rn[3];
    div96by96(r10, mb, qn, rn);
    uint32_t next = s21_u32(qn[0]);
    int round_up = (next > 5) || (next == 5 && (s21_u32(out.bits[0]) & 1u));
    if (round_up) {
      uint64_t s = (uint64_t)s21_u32(out.bits[0]) + 1ull;
      out.bits[0] = s21_i32u((uint32_t)s);
      uint64_t carry = s >> 32;
      if (carry) {
        s = (uint64_t)s21_u32(out.bits[1]) + carry;
        out.bits[1] = s21_i32u((uint32_t)s);
        carry = s >> 32;
        if (carry) {
          s = (uint64_t)s21_u32(out.bits[2]) + carry;
          out.bits[2] = s21_i32u((uint32_t)s);
          if (s >> 32) {
            (void)div10_96(out.bits);
            --scale;
          }
        }
      }
    }
  }

  *res = out;
  s21_set_scale(res, scale);
  s21_set_sign(res, sign);
  return S21_OK;
}

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  if (!dst) {
    return S21_CONVERT_ERROR;
  }
  s21_set_zero(dst);
  if (src == 0) {
    return S21_OK;
  }

  if (src < 0) {
    s21_set_sign(dst, 1);
    uint32_t mag =
        (src == INT32_MIN) ? (uint32_t)INT32_MAX + 1u : (uint32_t)(-src);
    dst->bits[0] = (int)mag;
  } else {
    dst->bits[0] = src;
  }
  s21_set_scale(dst, 0);
  return S21_OK;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  if (!dst) {
    return S21_CONVERT_ERROR;
  }
  s21_set_zero(dst);
  if (!isfinite(src)) {
    return S21_CONVERT_ERROR;
  }

  float xf = src;
  int neg = (xf < 0.0f);
  if (neg) {
    xf = -xf;
  }

  if (xf == 0.0f) {
    s21_set_scale(dst, 0);
    return S21_OK;
  }
  if (xf <= 1.0e-28f) {
    return S21_CONVERT_ERROR;
  }
  if ((double)xf > 7.9228162514264338e28) {
    return S21_CONVERT_ERROR;
  }

  double d = (double)xf;
  int scale = 0;
  while (d < 1e6 && scale < 28) {
    d *= 10.0;
    ++scale;
  }
  while (d >= 1e7 && scale > 0) {
    d /= 10.0;
    --scale;
  }

  uint64_t mant = (uint64_t)llround(d);
  if (mant == 10000000ull) {
    mant = 1000000ull;
    if (scale > 0) {
      --scale;
    }
  }

  dst->bits[0] = (int)(uint32_t)(mant & 0xFFFFFFFFu);
  dst->bits[1] = (int)(uint32_t)((mant >> 32) & 0xFFFFFFFFu);
  dst->bits[2] = 0;
  s21_set_scale(dst, scale);
  s21_set_sign(dst, neg);

  while (scale > 0) {
    int tmp[3] = {dst->bits[0], dst->bits[1], dst->bits[2]};
    if (div10_96(tmp) != 0u) {
      break;
    }
    dst->bits[0] = tmp[0];
    dst->bits[1] = tmp[1];
    dst->bits[2] = tmp[2];
    --scale;
    s21_set_scale(dst, scale);
  }
  return S21_OK;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst) {
    return S21_CONVERT_ERROR;
  }
  int scale = s21_get_scale(&src);
  while (scale > 0 && !s21_is_zero(&src)) {
    (void)div10_96(src.bits);
    --scale;
  }
  s21_set_scale(&src, 0);

  if (src.bits[1] != 0 || src.bits[2] != 0) {
    return S21_CONVERT_ERROR;
  }

  uint32_t mag = s21_u32(src.bits[0]);
  int sign = s21_get_sign(&src);
  if (!sign) {
    if (mag > (uint32_t)INT32_MAX) {
      return S21_CONVERT_ERROR;
    }
    *dst = (int)mag;
  } else {
    if (mag > (uint32_t)INT32_MAX + 1u) {
      return S21_CONVERT_ERROR;
    }
    *dst = (mag == (uint32_t)INT32_MAX + 1u) ? INT32_MIN : -(int)mag;
  }
  return S21_OK;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (!dst) {
    return S21_CONVERT_ERROR;
  }
  int sign = s21_get_sign(&src);
  int sc = s21_get_scale(&src);

  double mag = (double)s21_u32(src.bits[0]) +
               (double)s21_u32(src.bits[1]) * 4294967296.0 +
               (double)s21_u32(src.bits[2]) * 18446744073709551616.0;
  while (sc-- > 0) {
    mag /= 10.0;
  }
  if (sign) {
    mag = -mag;
  }
  *dst = (float)mag;
  return S21_OK;
}

int s21_truncate(s21_decimal v, s21_decimal *res) {
  if (!res) {
    return S21_CALC_ERROR;
  }
  *res = v;
  int sc = s21_get_scale(res);
  while (sc > 0 && !s21_is_zero(res)) {
    (void)div10_96(res->bits);
    --sc;
  }
  s21_set_scale(res, 0);
  return S21_OK;
}

int s21_floor(s21_decimal v, s21_decimal *res) {
  if (!res) {
    return S21_CALC_ERROR;
  }
  s21_decimal t;
  s21_truncate(v, &t);

  int had_frac = (s21_get_scale(&v) != 0) && !s21_is_equal(v, t);
  int sign = s21_get_sign(&v);

  if (sign && had_frac && !s21_is_zero(&t)) {
    s21_decimal one;
    s21_from_int_to_decimal(1, &one);
    s21_set_sign(&one, 1);
    s21_add(t, one, &t);
  } else if (sign && had_frac && s21_is_zero(&t)) {
    s21_from_int_to_decimal(-1, &t);
  }
  *res = t;
  return S21_OK;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  if (!result) {
    return S21_CALC_ERROR;
  }

  s21_decimal v = value;
  int sign = s21_get_sign(&v);
  int sc = s21_get_scale(&v);

  if (sc == 0 || s21_is_zero(&v)) {
    *result = v;
    s21_set_scale(result, 0);
    return S21_OK;
  }

  while (sc > 1 && !s21_is_zero(&v)) {
    (void)div10_96(v.bits);
    sc--;
  }

  int tmp[3] = {v.bits[0], v.bits[1], v.bits[2]};
  uint32_t rem = div10_96(tmp);

  v.bits[0] = tmp[0];
  v.bits[1] = tmp[1];
  v.bits[2] = tmp[2];
  s21_set_scale(&v, 0);

  if (rem >= 5) {
    uint64_t s = (uint64_t)(uint32_t)v.bits[0] + 1ull;
    v.bits[0] = (int)(uint32_t)s;
    uint64_t carry = s >> 32;
    if (carry) {
      s = (uint64_t)(uint32_t)v.bits[1] + carry;
      v.bits[1] = (int)(uint32_t)s;
      carry = s >> 32;
      if (carry) {
        s = (uint64_t)(uint32_t)v.bits[2] + carry;
        v.bits[2] = (int)(uint32_t)s;
        if (s >> 32) {
          return S21_CALC_ERROR;
        }
      }
    }
  }

  s21_set_sign(&v, sign);
  *result = v;
  return S21_OK;
}

int s21_negate(s21_decimal v, s21_decimal *res) {
  if (!res) {
    return S21_CALC_ERROR;
  }
  *res = v;
  if (s21_is_zero(res)) {
    s21_set_sign(res, 0);
  } else {
    s21_set_sign(res, !s21_get_sign(res));
  }
  return S21_OK;
}
