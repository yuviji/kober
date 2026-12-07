typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
long double logl(long double);
long double log1pl(long double);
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

long double asinhl(long double x)
{
  union ldshape u = {x};
  unsigned int e = u.i.se & 0x7fff;
  unsigned int s = u.i.se >> 15;
  u.i.se = e;
  x = u.f;
  if (e >= (0x3fff + 32))
  {
    x = logl(x) + 0.693147180559945309417232121458176568L;
  }
  else
    if (e >= (0x3fff + 1))
  {
    x = logl((2 * x) + (1 / (sqrtl((x * x) + 1) + x)));
  }
  else
    if (e >= (0x3fff - 32))
  {
    x = log1pl(x + ((x * x) / (sqrtl((x * x) + 1) + 1)));
  }
  else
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
  }
  return (s) ? (-x) : (x);
}

