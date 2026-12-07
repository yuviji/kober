typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
long double expl(long double);
long double expm1l(long double);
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

long double coshl(long double x)
{
  union ldshape u = {x};
  unsigned int ex = u.i.se & 0x7fff;
  uint32_t w;
  long double t;
  u.i.se = ex;
  x = u.f;
  w = u.i.m >> 32;
  if ((ex < (0x3fff - 1)) || ((ex == (0x3fff - 1)) && (w < 0xb17217f7)))
  {
    if (ex < (0x3fff - 32))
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
      return 1;
    }
    t = expm1l(x);
    return 1 + ((t * t) / (2 * (1 + t)));
  }
  if ((ex < (0x3fff + 13)) || ((ex == (0x3fff + 13)) && (w < 0xb17217f7)))
  {
    t = expl(x);
    return 0.5 * (t + (1 / t));
  }
  t = expl(0.5 * x);
  return (0.5 * t) * t;
}

