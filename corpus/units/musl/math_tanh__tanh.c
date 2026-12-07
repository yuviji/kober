typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef double double_t;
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

double tanh(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {.f = x};
  uint32_t w;
  int sign;
  double_t t;
  sign = u.i >> 63;
  u.i &= ((uint64_t) (-1)) / 2;
  x = u.f;
  w = u.i >> 32;
  if (w > 0x3fe193ea)
  {
    if (w > 0x40340000)
    {
      t = 1 - (0 / x);
    }
    else
    {
      t = expm1(2 * x);
      t = 1 - (2 / (t + 2));
    }
  }
  else
    if (w > 0x3fd058ae)
  {
    t = expm1(2 * x);
    t = t / (t + 2);
  }
  else
    if (w >= 0x00100000)
  {
    t = expm1((-2) * x);
    t = (-t) / (t + 2);
  }
  else
  {
    do
    {
      if ((sizeof((float) x)) == (sizeof(float)))
      {
        fp_force_evalf((float) x);
      }
      else
        if ((sizeof((float) x)) == (sizeof(double)))
      {
        fp_force_eval((float) x);
      }
      else
      {
        fp_force_evall((float) x);
      }
    }
    while (0);
    t = x;
  }
  return (sign) ? (-t) : (t);
}

