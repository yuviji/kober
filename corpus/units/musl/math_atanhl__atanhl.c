typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
long double log1pl(long double);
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

long double atanhl(long double x)
{
  union ldshape u = {x};
  unsigned int e = u.i.se & 0x7fff;
  unsigned int s = u.i.se >> 15;
  u.i.se = e;
  x = u.f;
  if (e < (0x3ff - 1))
  {
    if (e < (0x3ff - (64 / 2)))
    {
      if (e == 0)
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
    }
    else
    {
      x = 0.5 * log1pl((2 * x) + (((2 * x) * x) / (1 - x)));
    }
  }
  else
  {
    x = 0.5 * log1pl(2 * (x / (1 - x)));
  }
  return (s) ? (-x) : (x);
}

