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
static const double s1pio2 = 1 * 1.57079632679489661923;
static const double s2pio2 = 2 * 1.57079632679489661923;
static const double s3pio2 = 3 * 1.57079632679489661923;
static const double s4pio2 = 4 * 1.57079632679489661923;
float sinf(float x)
{
  double y;
  uint32_t ix;
  int n;
  int sign;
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
        if ((sizeof((ix < 0x00800000) ? (x / 0x1p120f) : (x + 0x1p120f))) == (sizeof(float)))
        {
          fp_force_evalf((ix < 0x00800000) ? (x / 0x1p120f) : (x + 0x1p120f));
        }
        else
          if ((sizeof((ix < 0x00800000) ? (x / 0x1p120f) : (x + 0x1p120f))) == (sizeof(double)))
        {
          fp_force_eval((ix < 0x00800000) ? (x / 0x1p120f) : (x + 0x1p120f));
        }
        else
        {
          fp_force_evall((ix < 0x00800000) ? (x / 0x1p120f) : (x + 0x1p120f));
        }
      }
      while (0);
      return x;
    }
    return __sindf(x);
  }
  if (ix <= 0x407b53d1)
  {
    if (ix <= 0x4016cbe3)
    {
      if (sign)
        return -__cosdf(x + s1pio2);
      else
        return __cosdf(x - s1pio2);
    }
    return __sindf((sign) ? (-(x + s2pio2)) : (-(x - s2pio2)));
  }
  if (ix <= 0x40e231d5)
  {
    if (ix <= 0x40afeddf)
    {
      if (sign)
        return __cosdf(x + s3pio2);
      else
        return -__cosdf(x - s3pio2);
    }
    return __sindf((sign) ? (x + s4pio2) : (x - s4pio2));
  }
  if (ix >= 0x7f800000)
    return x - x;
  n = __rem_pio2f(x, &y);
  switch (n & 3)
  {
    case 0:
      return __sindf(y);

    case 1:
      return __cosdf(y);

    case 2:
      return __sindf(-y);

    default:
      return -__cosdf(y);

  }

}

