typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
long double __math_invalidl(long double);
extern const uint16_t __rsqrt_tab[128];
typedef struct 
{
  uint64_t hi;
  uint64_t lo;
} u128;
inline static long double mkldbl(uint64_t top, u128 x)
{
  union ldshape u;
  u.i.se = top;
  u.i.m = x.lo;
  if (top & 0x7fff)
    u.i.m |= 0x8000000000000000;
  return u.f;
}

inline static u128 asu128(long double x)
{
  union ldshape u = {.f = x};
  u128 r;
  r.lo = u.i.m << 49;
  r.hi = u.i.m >> 15;
  r.hi &= 0x0000ffffffffffff;
  r.hi |= ((uint64_t) u.i.se) << 48;
  return r;
}

inline static uint32_t mul32(uint32_t a, uint32_t b)
{
  return (((uint64_t) a) * b) >> 32;
}

inline static uint64_t mul64(uint64_t a, uint64_t b)
{
  uint64_t ahi = a >> 32;
  uint64_t alo = a & 0xffffffff;
  uint64_t bhi = b >> 32;
  uint64_t blo = b & 0xffffffff;
  return ((ahi * bhi) + ((ahi * blo) >> 32)) + ((alo * bhi) >> 32);
}

inline static u128 add64(u128 a, uint64_t b)
{
  u128 r;
  r.lo = a.lo + b;
  r.hi = a.hi;
  if (r.lo < a.lo)
    r.hi++;
  return r;
}

inline static u128 add128(u128 a, u128 b)
{
  u128 r;
  r.lo = a.lo + b.lo;
  r.hi = a.hi + b.hi;
  if (r.lo < a.lo)
    r.hi++;
  return r;
}

inline static u128 sub64(u128 a, uint64_t b)
{
  u128 r;
  r.lo = a.lo - b;
  r.hi = a.hi;
  if (a.lo < b)
    r.hi--;
  return r;
}

inline static u128 sub128(u128 a, u128 b)
{
  u128 r;
  r.lo = a.lo - b.lo;
  r.hi = a.hi - b.hi;
  if (a.lo < b.lo)
    r.hi--;
  return r;
}

inline static u128 lsh(u128 a, int n)
{
  if (n == 0)
    return a;
  if (n >= 64)
  {
    a.hi = a.lo << (n - 64);
    a.lo = 0;
  }
  else
  {
    a.hi = (a.hi << n) | (a.lo >> (64 - n));
    a.lo = a.lo << n;
  }
  return a;
}

inline static u128 rsh(u128 a, int n)
{
  if (n == 0)
    return a;
  if (n >= 64)
  {
    a.lo = a.hi >> (n - 64);
    a.hi = 0;
  }
  else
  {
    a.lo = (a.lo >> n) | (a.hi << (64 - n));
    a.hi = a.hi >> n;
  }
  return a;
}

inline static u128 mul64_128(uint64_t a, uint64_t b)
{
  u128 r;
  uint64_t ahi = a >> 32;
  uint64_t alo = a & 0xffffffff;
  uint64_t bhi = b >> 32;
  uint64_t blo = b & 0xffffffff;
  uint64_t lo1 = (((ahi * blo) & 0xffffffff) + ((alo * bhi) & 0xffffffff)) + ((alo * blo) >> 32);
  uint64_t lo2 = (alo * blo) & 0xffffffff;
  r.hi = (((ahi * bhi) + ((ahi * blo) >> 32)) + ((alo * bhi) >> 32)) + (lo1 >> 32);
  r.lo = (lo1 << 32) + lo2;
  return r;
}

inline static u128 mul128(u128 a, u128 b)
{
  u128 hi = mul64_128(a.hi, b.hi);
  uint64_t m1 = mul64(a.hi, b.lo);
  uint64_t m2 = mul64(a.lo, b.hi);
  return add64(add64(hi, m1), m2);
}

inline static u128 mul128_tail(u128 a, u128 b)
{
  u128 lo = mul64_128(a.lo, b.lo);
  lo.hi += (a.hi * b.lo) + (a.lo * b.hi);
  return lo;
}

long double sqrtl(long double x)
{
  u128 ix;
  u128 ml;
  uint64_t top;
  ix = asu128(x);
  top = ix.hi >> 48;
  if (__builtin_expect((top - 0x0001) >= (0x7fff - 0x0001), 0))
  {
    if (((2 * ix.hi) == 0) && (ix.lo == 0))
      return x;
    if ((ix.hi == 0x7fff000000000000) && (ix.lo == 0))
      return x;
    if (top >= 0x7fff)
      return __math_invalidl(x);
    ix = asu128(x * 0x1p112);
    top = ix.hi >> 48;
    top -= 112;
  }
  int even = top & 1;
  ml = lsh(ix, 15);
  ml.hi |= 0x8000000000000000;
  if (even)
    ml = rsh(ml, 1);
  top = (top + 0x3fff) >> 1;
  const uint64_t three = 0xc0000000;
  uint64_t r;
  uint64_t s;
  uint64_t d;
  uint64_t u;
  uint64_t i;
  i = (ix.hi >> 42) % 128;
  r = ((uint32_t) __rsqrt_tab[i]) << 16;
  s = mul32(ml.hi >> 32, r);
  d = mul32(s, r);
  u = three - d;
  r = mul32(u, r) << 1;
  r = r << 32;
  s = mul64(ml.hi, r);
  d = mul64(s, r);
  u = (three << 32) - d;
  r = mul64(u, r) << 1;
  s = mul64(u, s) << 1;
  d = mul64(s, r);
  u = (three << 32) - d;
  r = mul64(u, r) << 1;
  const u128 threel = {.hi = three << 32, .lo = 0};
  u128 rl;
  u128 sl;
  u128 dl;
  u128 ul;
  rl.hi = r;
  rl.lo = 0;
  sl = mul128(ml, rl);
  dl = mul128(sl, rl);
  ul = sub128(threel, dl);
  sl = mul128(ul, sl);
  sl = rsh(sub64(sl, 4), 125 - (64 - 1));
  long double y;
  u128 d2;
  u128 d1;
  u128 d0;
  d0 = sub128(lsh(ml, (2 * (64 - 1)) - 126), mul128_tail(sl, sl));
  d1 = sub128(sl, d0);
  d2 = add128(add64(sl, 1), d1);
  sl = add64(sl, d1.hi >> 63);
  y = mkldbl(top, sl);
  if (1)
  {
    top = (__builtin_expect((d2.hi | d2.lo) == 0, 0)) ? (0) : (1);
    top |= ((d1.hi ^ d2.hi) & 0x8000000000000000) >> 48;
    y += mkldbl(top, (u128){0});
  }
  return y;
}

