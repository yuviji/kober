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

static const long double toint = 1 / 1.0842021724855044340e-19L;
long double truncl(long double x)
{
  union ldshape u = {x};
  int e = u.i.se & 0x7fff;
  int s = u.i.se >> 15;
  long double y;
  if (e >= ((0x3fff + 64) - 1))
    return x;
  if (e <= (0x3fff - 1))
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
    return x * 0;
  }
  if (s)
    x = -x;
  y = ((x + toint) - toint) - x;
  if (y > 0)
    y -= 1;
  x += y;
  return (s) ? (-x) : (x);
}

