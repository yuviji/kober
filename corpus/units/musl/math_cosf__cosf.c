typedef unsigned int uint32_t;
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

int __rem_pio2f(float, double *);
float __sindf(double);
float __cosdf(double);
static const double c1pio2 = 1 * 1.57079632679489661923;
static const double c2pio2 = 2 * 1.57079632679489661923;
static const double c3pio2 = 3 * 1.57079632679489661923;
static const double c4pio2 = 4 * 1.57079632679489661923;
float cosf(float x)
{
  double y;
  uint32_t ix;
  unsigned int n;
  unsigned int sign;
  do
  {
    ix = ((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i;
  }
  while (0);
  sign = ix >> 31;
  ix &= 0x7fffffff;
  if (ix <= 0x3f490fda)
  {
    if (ix < 0x39800000)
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
      return 1.0f;
    }
    return __cosdf(x);
  }
  if (ix <= 0x407b53d1)
  {
    if (ix > 0x4016cbe3)
      return -__cosdf((sign) ? (x + c2pio2) : (x - c2pio2));
    else
    {
      if (sign)
        return __sindf(x + c1pio2);
      else
        return __sindf(c1pio2 - x);
    }
  }
  if (ix <= 0x40e231d5)
  {
    if (ix > 0x40afeddf)
      return __cosdf((sign) ? (x + c4pio2) : (x - c4pio2));
    else
    {
      if (sign)
        return __sindf((-x) - c3pio2);
      else
        return __sindf(x - c3pio2);
    }
  }
  if (ix >= 0x7f800000)
    return x - x;
  n = __rem_pio2f(x, &y);
  switch (n & 3)
  {
    case 0:
      return __cosdf(y);

    case 1:
      return __sindf(-y);

    case 2:
      return -__cosdf(y);

    default:
      return __sindf(y);

  }

}

