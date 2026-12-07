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

int ilogbl(long double x)
{
  #pragma STDC FENV_ACCESS ON
  union ldshape u = {x};
  uint64_t m = u.i.m;
  int e = u.i.se & 0x7fff;
  if (!e)
  {
    if (m == 0)
    {
      do
      {
        if ((sizeof(0 / 0.0f)) == (sizeof(float)))
        {
          fp_force_evalf(0 / 0.0f);
        }
        else
          if ((sizeof(0 / 0.0f)) == (sizeof(double)))
        {
          fp_force_eval(0 / 0.0f);
        }
        else
        {
          fp_force_evall(0 / 0.0f);
        }
      }
      while (0);
      return (-1) - 0x7fffffff;
    }
    for (e = (-0x3fff) + 1; (m >> 63) == 0; e--, m <<= 1)
      ;

    return e;
  }
  if (e == 0x7fff)
  {
    do
    {
      if ((sizeof(0 / 0.0f)) == (sizeof(float)))
      {
        fp_force_evalf(0 / 0.0f);
      }
      else
        if ((sizeof(0 / 0.0f)) == (sizeof(double)))
      {
        fp_force_eval(0 / 0.0f);
      }
      else
      {
        fp_force_evall(0 / 0.0f);
      }
    }
    while (0);
    return (m << 1) ? ((-1) - 0x7fffffff) : (0x7fffffff);
  }
  return e - 0x3fff;
}

