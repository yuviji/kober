typedef unsigned long uint64_t;
double log(double);
double log1p(double);
double sqrt(double);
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

double asinh(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {.f = x};
  unsigned int e = (u.i >> 52) & 0x7ff;
  unsigned int s = u.i >> 63;
  u.i &= ((uint64_t) (-1)) / 2;
  x = u.f;
  if (e >= (0x3ff + 26))
  {
    x = log(x) + 0.693147180559945309417232121458176568;
  }
  else
    if (e >= (0x3ff + 1))
  {
    x = log((2 * x) + (1 / (sqrt((x * x) + 1) + x)));
  }
  else
    if (e >= (0x3ff - 26))
  {
    x = log1p(x + ((x * x) / (sqrt((x * x) + 1) + 1)));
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

