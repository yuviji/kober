typedef unsigned long uint64_t;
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

double trunc(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  int e = (((int) ((u.i >> 52) & 0x7ff)) - 0x3ff) + 12;
  uint64_t m;
  if (e >= (52 + 12))
    return x;
  if (e < 12)
    e = 1;
  m = (-1ULL) >> e;
  if ((u.i & m) == 0)
    return x;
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
  u.i &= ~m;
  return u.f;
}

