typedef unsigned long uint64_t;
typedef double double_t;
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

static const double_t toint = 1 / 2.22044604925031308085e-16;
double round(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  int e = (u.i >> 52) & 0x7ff;
  double_t y;
  if (e >= (0x3ff + 52))
    return x;
  if (u.i >> 63)
    x = -x;
  if (e < (0x3ff - 1))
  {
    do
    {
      if ((sizeof(x + toint)) == (sizeof(float)))
      {
        fp_force_evalf(x + toint);
      }
      else
        if ((sizeof(x + toint)) == (sizeof(double)))
      {
        fp_force_eval(x + toint);
      }
      else
      {
        fp_force_evall(x + toint);
      }
    }
    while (0);
    return 0 * u.f;
  }
  y = ((x + toint) - toint) - x;
  if (y > 0.5)
    y = (y + x) - 1;
  else
    if (y <= (-0.5))
    y = (y + x) + 1;
  else
    y = y + x;
  if (u.i >> 63)
    y = -y;
  return y;
}

