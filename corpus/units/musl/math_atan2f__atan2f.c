typedef unsigned int uint32_t;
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

float atanf(float);
float fabsf(float);
static const float pi = 3.1415927410e+00;
static const float pi_lo = -8.7422776573e-08;
float atan2f(float y, float x)
{
  float z;
  uint32_t m;
  uint32_t ix;
  uint32_t iy;
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0))))
    return x + y;
  do
  {
    ix = ((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i;
  }
  while (0);
  do
  {
    iy = ((union 
    {
      float _f;
      uint32_t _i;
    }){y})._i;
  }
  while (0);
  if (ix == 0x3f800000)
    return atanf(y);
  m = ((iy >> 31) & 1) | ((ix >> 30) & 2);
  ix &= 0x7fffffff;
  iy &= 0x7fffffff;
  if (iy == 0)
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
  if (ix == 0)
    return (m & 1) ? ((-pi) / 2) : (pi / 2);
  if (ix == 0x7f800000)
  {
    if (iy == 0x7f800000)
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
          return 0.0f;

        case 1:
          return -0.0f;

        case 2:
          return pi;

        case 3:
          return -pi;

      }

    }
  }
  if (((ix + (26 << 23)) < iy) || (iy == 0x7f800000))
    return (m & 1) ? ((-pi) / 2) : (pi / 2);
  if ((m & 2) && ((iy + (26 << 23)) < ix))
    z = 0.0;
  else
    z = atanf(fabsf(y / x));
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

