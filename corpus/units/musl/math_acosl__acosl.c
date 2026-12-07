typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
long double sqrtl(long double);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
extern const long double __pio2_hi;
extern const long double __pio2_lo;
long double __invtrigl_R(long double z);
long double acosl(long double x)
{
  union ldshape u = {x};
  long double z;
  long double s;
  long double c;
  long double f;
  uint16_t e = u.i.se & 0x7fff;
  if (e >= 0x3fff)
  {
    if (x == 1)
      return 0;
    if (x == (-1))
      return (2 * __pio2_hi) + 0x1p-120f;
    return 0 / (x - x);
  }
  if (e < (0x3fff - 1))
  {
    if (e < ((0x3fff - 64) - 1))
      return __pio2_hi + 0x1p-120f;
    return __pio2_hi - (((__invtrigl_R(x * x) * x) - __pio2_lo) + x);
  }
  if (u.i.se >> 15)
  {
    z = (1 + x) * 0.5;
    s = sqrtl(z);
    return 2 * (__pio2_hi - (((__invtrigl_R(z) * s) - __pio2_lo) + s));
  }
  z = (1 - x) * 0.5;
  s = sqrtl(z);
  u.f = s;
  u.i.m &= (-1ULL) << 32;
  f = u.f;
  c = (z - (f * f)) / (s + f);
  return 2 * (((__invtrigl_R(z) * s) + c) + f);
}

