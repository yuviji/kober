typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double exp(double);
double expm1(double);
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

double __expo2(double, double);
double cosh(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {.f = x};
  uint32_t w;
  double t;
  u.i &= ((uint64_t) (-1)) / 2;
  x = u.f;
  w = u.i >> 32;
  if (w < 0x3fe62e42)
  {
    if (w < (0x3ff00000 - (26 << 20)))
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
    t = expm1(x);
    return 1 + ((t * t) / (2 * (1 + t)));
  }
  if (w < 0x40862e42)
  {
    t = exp(x);
    return 0.5 * (t + (1 / t));
  }
  t = __expo2(x, 1.0);
  return t;
}

