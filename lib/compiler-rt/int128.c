#include <stddef.h>

typedef unsigned long u64;
typedef long i64;

typedef struct {
  u64 lo;
  u64 hi;
} mcc_u128;

typedef struct {
  u64 lo;
  i64 hi;
} mcc_i128;

static int u128_is_zero(mcc_u128 x) {
  return x.lo == 0 && x.hi == 0;
}

static int u128_cmp(mcc_u128 a, mcc_u128 b) {
  if (a.hi != b.hi)
    return a.hi > b.hi ? 1 : -1;
  if (a.lo != b.lo)
    return a.lo > b.lo ? 1 : -1;
  return 0;
}

static mcc_u128 u128_sub(mcc_u128 a, mcc_u128 b) {
  mcc_u128 r;
  r.lo = a.lo - b.lo;
  r.hi = a.hi - b.hi - (a.lo < b.lo);
  return r;
}

static mcc_u128 u128_shl1(mcc_u128 x) {
  mcc_u128 r;
  r.hi = (x.hi << 1) | (x.lo >> 63);
  r.lo = x.lo << 1;
  return r;
}

static int u128_bit(mcc_u128 x, int bit) {
  if (bit < 64)
    return (x.lo >> bit) & 1;
  return (x.hi >> (bit - 64)) & 1;
}

static void u128_set_bit(mcc_u128 *x, int bit) {
  if (bit < 64)
    x->lo |= 1UL << bit;
  else
    x->hi |= 1UL << (bit - 64);
}

static mcc_u128 u128_neg(mcc_u128 x) {
  x.lo = ~x.lo + 1;
  x.hi = ~x.hi + (x.lo == 0);
  return x;
}

static mcc_u128 udivmodti4(mcc_u128 n, mcc_u128 d, mcc_u128 *rem) {
  mcc_u128 q = {0, 0};
  mcc_u128 r = {0, 0};

  if (u128_is_zero(d))
    __builtin_trap();

  for (int i = 127; i >= 0; i--) {
    r = u128_shl1(r);
    r.lo |= u128_bit(n, i);
    if (u128_cmp(r, d) >= 0) {
      r = u128_sub(r, d);
      u128_set_bit(&q, i);
    }
  }

  if (rem)
    *rem = r;
  return q;
}

mcc_u128 __udivti3(mcc_u128 a, mcc_u128 b) {
  return udivmodti4(a, b, NULL);
}

mcc_u128 __umodti3(mcc_u128 a, mcc_u128 b) {
  mcc_u128 r;
  udivmodti4(a, b, &r);
  return r;
}

mcc_i128 __divti3(mcc_i128 a, mcc_i128 b) {
  int neg = 0;
  mcc_u128 ua = {a.lo, (u64)a.hi};
  mcc_u128 ub = {b.lo, (u64)b.hi};

  if (a.hi < 0) {
    ua = u128_neg(ua);
    neg = !neg;
  }
  if (b.hi < 0) {
    ub = u128_neg(ub);
    neg = !neg;
  }

  mcc_u128 q = udivmodti4(ua, ub, NULL);
  if (neg)
    q = u128_neg(q);
  return (mcc_i128){q.lo, (i64)q.hi};
}

mcc_i128 __modti3(mcc_i128 a, mcc_i128 b) {
  int neg = a.hi < 0;
  mcc_u128 ua = {a.lo, (u64)a.hi};
  mcc_u128 ub = {b.lo, (u64)b.hi};

  if (a.hi < 0)
    ua = u128_neg(ua);
  if (b.hi < 0)
    ub = u128_neg(ub);

  mcc_u128 r;
  udivmodti4(ua, ub, &r);
  if (neg)
    r = u128_neg(r);
  return (mcc_i128){r.lo, (i64)r.hi};
}
