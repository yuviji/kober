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
double ceil(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  int e = (u.i >> 52) & 0x7ff;
  double_t y;
  if ((e >= (0x3ff + 52)) || (x == 0))
    return x;
  if (u.i >> 63)
    y = ((x - toint) + toint) - x;
  else
    y = ((x + toint) - toint) - x;
  if (e <= (0x3ff - 1))
  {
    do
    {
      if ((sizeof(y)) == (sizeof(float)))
      {
        fp_force_evalf(y);
      }
      else
        if ((sizeof(y)) == (sizeof(double)))
      {
        fp_force_eval(y);
      }
      else
      {
        fp_force_evall(y);
      }
    }
    while (0);
    return (u.i >> 63) ? (-0.0) : (1);
  }
  if (y < 0)
    return (x + y) + 1;
  return x + y;
}

