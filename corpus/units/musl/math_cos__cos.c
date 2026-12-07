typedef unsigned int uint32_t;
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

int __rem_pio2(double, double *);
double __sin(double, double, int);
double __cos(double, double);
double cos(double x)
{
  double y[2];
  uint32_t ix;
  unsigned int n;
  do
  {
    ix = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i >> 32;
  }
  while (0);
  ix &= 0x7fffffff;
  if (ix <= 0x3fe921fb)
  {
    if (ix < 0x3e46a09e)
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
      return 1.0;
    }
    return __cos(x, 0);
  }
  if (ix >= 0x7ff00000)
    return x - x;
  n = __rem_pio2(x, y);
  switch (n & 3)
  {
    case 0:
      return __cos(y[0], y[1]);

    case 1:
      return -__sin(y[0], y[1], 1);

    case 2:
      return -__cos(y[0], y[1]);

    default:
      return __sin(y[0], y[1], 1);

  }

}

