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

int ilogb(double x)
{
  #pragma STDC FENV_ACCESS ON
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  uint64_t i = u.i;
  int e = (i >> 52) & 0x7ff;
  if (!e)
  {
    i <<= 12;
    if (i == 0)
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
    for (e = -0x3ff; (i >> 63) == 0; e--, i <<= 1)
      ;

    return e;
  }
  if (e == 0x7ff)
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
    return (i << 12) ? ((-1) - 0x7fffffff) : (0x7fffffff);
  }
  return e - 0x3ff;
}

