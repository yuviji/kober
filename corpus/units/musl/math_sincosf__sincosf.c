typedef unsigned int uint32_t;
typedef float float_t;
double cos(double);
double sin(double);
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
void sincosf(float x, float *sin, float *cos)
{
  double y;
  float_t s;
  float_t c;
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
        if ((sizeof((ix < 0x00100000) ? (x / 0x1p120f) : (x + 0x1p120f))) == (sizeof(float)))
        {
          fp_force_evalf((ix < 0x00100000) ? (x / 0x1p120f) : (x + 0x1p120f));
        }
        else
          if ((sizeof((ix < 0x00100000) ? (x / 0x1p120f) : (x + 0x1p120f))) == (sizeof(double)))
        {
          fp_force_eval((ix < 0x00100000) ? (x / 0x1p120f) : (x + 0x1p120f));
        }
        else
        {
          fp_force_evall((ix < 0x00100000) ? (x / 0x1p120f) : (x + 0x1p120f));
        }
      }
      while (0);
      *sin = x;
      *cos = 1.0f;
      return;
    }
    *sin = __sindf(x);
    *cos = __cosdf(x);
    return;
  }
  if (ix <= 0x407b53d1)
  {
    if (ix <= 0x4016cbe3)
    {
      if (sign)
      {
        *sin = -__cosdf(x + s1pio2);
        *cos = __sindf(x + s1pio2);
      }
      else
      {
        *sin = __cosdf(s1pio2 - x);
        *cos = __sindf(s1pio2 - x);
      }
      return;
    }
    *sin = -__sindf((sign) ? (x + s2pio2) : (x - s2pio2));
    *cos = -__cosdf((sign) ? (x + s2pio2) : (x - s2pio2));
    return;
  }
  if (ix <= 0x40e231d5)
  {
    if (ix <= 0x40afeddf)
    {
      if (sign)
      {
        *sin = __cosdf(x + s3pio2);
        *cos = -__sindf(x + s3pio2);
      }
      else
      {
        *sin = -__cosdf(x - s3pio2);
        *cos = __sindf(x - s3pio2);
      }
      return;
    }
    *sin = __sindf((sign) ? (x + s4pio2) : (x - s4pio2));
    *cos = __cosdf((sign) ? (x + s4pio2) : (x - s4pio2));
    return;
  }
  if (ix >= 0x7f800000)
  {
    *sin = (*cos = x - x);
    return;
  }
  n = __rem_pio2f(x, &y);
  s = __sindf(y);
  c = __cosdf(y);
  switch (n & 3)
  {
    case 0:
      *sin = s;
      *cos = c;
      break;

    case 1:
      *sin = c;
      *cos = -s;
      break;

    case 2:
      *sin = -s;
      *cos = -c;
      break;

    case 3:

    default:
      *sin = -c;
      *cos = s;
      break;

  }

}

