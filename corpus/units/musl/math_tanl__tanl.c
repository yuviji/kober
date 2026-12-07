typedef unsigned short uint16_t;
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

int __rem_pio2l(long double, long double *);
long double __tanl(long double, long double, int);
long double tanl(long double x)
{
  union ldshape u = {x};
  long double y[2];
  unsigned int n;
  u.i.se &= 0x7fff;
  if (u.i.se == 0x7fff)
    return x - x;
  if (u.f < 0.78539816339744830962)
  {
    if (u.i.se < (0x3fff - (64 / 2)))
    {
      do
      {
        if ((sizeof((u.i.se == 0) ? (x * 0x1p-120f) : (x + 0x1p120f))) == (sizeof(float)))
        {
          fp_force_evalf((u.i.se == 0) ? (x * 0x1p-120f) : (x + 0x1p120f));
        }
        else
          if ((sizeof((u.i.se == 0) ? (x * 0x1p-120f) : (x + 0x1p120f))) == (sizeof(double)))
        {
          fp_force_eval((u.i.se == 0) ? (x * 0x1p-120f) : (x + 0x1p120f));
        }
        else
        {
          fp_force_evall((u.i.se == 0) ? (x * 0x1p-120f) : (x + 0x1p120f));
        }
      }
      while (0);
      return x;
    }
    return __tanl(x, 0, 0);
  }
  n = __rem_pio2l(x, y);
  return __tanl(y[0], y[1], n & 1);
}

