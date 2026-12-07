typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static double eval_as_double(double x)
{
  double y = x;
  return y;
}

double __math_invalid(double);
extern const uint16_t __rsqrt_tab[128];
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

double sqrt(double x)
{
  uint64_t ix;
  uint64_t top;
  uint64_t m;
  ix = ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i;
  top = ix >> 52;
  if (__builtin_expect((top - 0x001) >= (0x7ff - 0x001), 0))
  {
    if ((ix * 2) == 0)
      return x;
    if (ix == 0x7ff0000000000000)
      return x;
    if (ix > 0x7ff0000000000000)
      return __math_invalid(x);
    ix = ((union 
    {
      double _f;
      uint64_t _i;
    }){x * 0x1p52})._i;
    top = ix >> 52;
    top -= 52;
  }
  int even = top & 1;
  m = (ix << 11) | 0x8000000000000000;
  if (even)
    m >>= 1;
  top = (top + 0x3ff) >> 1;
  static const uint64_t three = 0xc0000000;
  uint64_t r;
  uint64_t s;
  uint64_t d;
  uint64_t u;
  uint64_t i;
  i = (ix >> 46) % 128;
  r = ((uint32_t) __rsqrt_tab[i]) << 16;
  s = mul32(m >> 32, r);
  d = mul32(s, r);
  u = three - d;
  r = mul32(r, u) << 1;
  s = mul32(s, u) << 1;
  d = mul32(s, r);
  u = three - d;
  r = mul32(r, u) << 1;
  r = r << 32;
  s = mul64(m, r);
  d = mul64(s, r);
  u = (three << 32) - d;
  s = mul64(s, u);
  s = (s - 2) >> 9;
  uint64_t d0;
  uint64_t d1;
  uint64_t d2;
  double y;
  double t;
  d0 = (m << 42) - (s * s);
  d1 = s - d0;
  d2 = (d1 + s) + 1;
  s += d1 >> 63;
  s &= 0x000fffffffffffff;
  s |= top << 52;
  y = ((union 
  {
    uint64_t _i;
    double _f;
  }){s})._f;
  if (1)
  {
    uint64_t tiny = (__builtin_expect(d2 == 0, 0)) ? (0) : (0x0010000000000000);
    tiny |= (d1 ^ d2) & 0x8000000000000000;
    t = ((union 
    {
      uint64_t _i;
      double _f;
    }){tiny})._f;
    y = eval_as_double(y + t);
  }
  return y;
}

