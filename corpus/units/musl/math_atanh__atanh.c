typedef unsigned long uint64_t;
typedef double double_t;
double log1p(double);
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

double atanh(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {.f = x};
  unsigned int e = (u.i >> 52) & 0x7ff;
  unsigned int s = u.i >> 63;
  double_t y;
  u.i &= ((uint64_t) (-1)) / 2;
  y = u.f;
  if (e < (0x3ff - 1))
  {
    if (e < (0x3ff - 32))
    {
      if (e == 0)
        do
      {
        if ((sizeof((float) y)) == (sizeof(float)))
        {
          fp_force_evalf((float) y);
        }
        else
          if ((sizeof((float) y)) == (sizeof(double)))
        {
          fp_force_eval((float) y);
        }
        else
        {
          fp_force_evall((float) y);
        }
      }
      while (0);
    }
    else
    {
      y = 0.5 * log1p((2 * y) + (((2 * y) * y) / (1 - y)));
    }
  }
  else
  {
    y = 0.5 * log1p(2 * (y / (1 - y)));
  }
  return (s) ? (-y) : (y);
}

