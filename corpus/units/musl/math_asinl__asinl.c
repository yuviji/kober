typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
long double fabsl(long double);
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
inline static void fp_force_evalf(float x)
{
  volatile float y;
  y = x;
}

inline static void fp_force_eval(double x)
{
  volatile double y;
  y = x;
}

inline static void fp_force_evall(long double x)
{
  volatile long double y;
  y = x;
}

extern const long double __pio2_hi;
extern const long double __pio2_lo;
long double __invtrigl_R(long double z);
long double asinl(long double x)
{
  union ldshape u = {x};
  long double z;
  long double r;
  long double s;
  uint16_t e = u.i.se & 0x7fff;
  int sign = u.i.se >> 15;
  if (e >= 0x3fff)
  {
    if ((x == 1) || (x == (-1)))
      return (x * __pio2_hi) + 0x1p-120f;
    return 0 / (x - x);
  }
  if (e < (0x3fff - 1))
  {
    if (e < (0x3fff - ((64 + 1) / 2)))
    {
      do
      {
        if ((sizeof(x + 0x1p120f)) == (sizeof(float)))
        {
          fp_force_evalf(x + 0x1p120f);
        }
        else
          if ((sizeof(x + 0x1p120f)) == (sizeof(double)))
        {
          fp_force_eval(x + 0x1p120f);
        }
        else
        {
          fp_force_evall(x + 0x1p120f);
        }
      }
      while (0);
      return x;
    }
    return x + (x * __invtrigl_R(x * x));
  }
  z = (1.0 - fabsl(x)) * 0.5;
  s = sqrtl(z);
  r = __invtrigl_R(z);
  if ((u.i.m >> 56) >= 0xf7)
  {
    x = __pio2_hi - ((2 * (s + (s * r))) - __pio2_lo);
  }
  else
  {
    long double f;
    long double c;
    u.f = s;
    u.i.m &= (-1ULL) << 32;
    f = u.f;
    c = (z - (f * f)) / (s + f);
    x = (0.5 * __pio2_hi) - ((((2 * s) * r) - (__pio2_lo - (2 * c))) - ((0.5 * __pio2_hi) - (2 * f)));
  }
  return (sign) ? (-x) : (x);
}

