typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
int __fpclassifyl(long double);
inline static unsigned int __FLOAT_BITS(float __f)
{
  union 
  {
    float __f;
    unsigned int __i;
  } __u;
  __u.__f = __f;
  return __u.__i;
}

inline static unsigned long long __DOUBLE_BITS(double __f)
{
  union 
  {
    double __f;
    unsigned long long __i;
  } __u;
  __u.__f = __f;
  return __u.__i;
}

double atan(double);
double fabs(double);
static const double pi = 3.1415926535897931160E+00;
static const double pi_lo = 1.2246467991473531772E-16;
double atan2(double y, double x)
{
  double z;
  uint32_t m;
  uint32_t lx;
  uint32_t ly;
  uint32_t ix;
  uint32_t iy;
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0))))
    return x + y;
  do
  {
    uint64_t __u = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i;
    ix = __u >> 32;
    lx = (uint32_t) __u;
  }
  while (0);
  do
  {
    uint64_t __u = ((union 
    {
      double _f;
      uint64_t _i;
    }){y})._i;
    iy = __u >> 32;
    ly = (uint32_t) __u;
  }
  while (0);
  if (((ix - 0x3ff00000) | lx) == 0)
    return atan(y);
  m = ((iy >> 31) & 1) | ((ix >> 30) & 2);
  ix = ix & 0x7fffffff;
  iy = iy & 0x7fffffff;
  if ((iy | ly) == 0)
  {
    switch (m)
    {
      case 0:

      case 1:
        return y;

      case 2:
        return pi;

      case 3:
        return -pi;

    }

  }
  if ((ix | lx) == 0)
    return (m & 1) ? ((-pi) / 2) : (pi / 2);
  if (ix == 0x7ff00000)
  {
    if (iy == 0x7ff00000)
    {
      switch (m)
      {
        case 0:
          return pi / 4;

        case 1:
          return (-pi) / 4;

        case 2:
          return (3 * pi) / 4;

        case 3:
          return ((-3) * pi) / 4;

      }

    }
    else
    {
      switch (m)
      {
        case 0:
          return 0.0;

        case 1:
          return -0.0;

        case 2:
          return pi;

        case 3:
          return -pi;

      }

    }
  }
  if (((ix + (64 << 20)) < iy) || (iy == 0x7ff00000))
    return (m & 1) ? ((-pi) / 2) : (pi / 2);
  if ((m & 2) && ((iy + (64 << 20)) < ix))
    z = 0;
  else
    z = atan(fabs(y / x));
  switch (m)
  {
    case 0:
      return z;

    case 1:
      return -z;

    case 2:
      return pi - (z - pi_lo);

    default:
      return (z - pi_lo) - pi;

  }

}

