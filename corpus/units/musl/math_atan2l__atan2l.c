typedef unsigned short uint16_t;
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

long double atanl(long double);
long double fabsl(long double);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
extern const long double __pio2_hi;
extern const long double __pio2_lo;
long double atan2l(long double y, long double x)
{
  union ldshape ux;
  union ldshape uy;
  long double z;
  int m;
  int ex;
  int ey;
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0))))
    return x + y;
  if (x == 1)
    return atanl(y);
  ux.f = x;
  uy.f = y;
  ex = ux.i.se & 0x7fff;
  ey = uy.i.se & 0x7fff;
  m = (2 * (ux.i.se >> 15)) | (uy.i.se >> 15);
  if (y == 0)
  {
    switch (m)
    {
      case 0:

      case 1:
        return y;

      case 2:
        return 2 * __pio2_hi;

      case 3:
        return (-2) * __pio2_hi;

    }

  }
  if (x == 0)
    return (m & 1) ? (-__pio2_hi) : (__pio2_hi);
  if (ex == 0x7fff)
  {
    if (ey == 0x7fff)
    {
      switch (m)
      {
        case 0:
          return __pio2_hi / 2;

        case 1:
          return (-__pio2_hi) / 2;

        case 2:
          return 1.5 * __pio2_hi;

        case 3:
          return (-1.5) * __pio2_hi;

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
          return 2 * __pio2_hi;

        case 3:
          return (-2) * __pio2_hi;

      }

    }
  }
  if (((ex + 120) < ey) || (ey == 0x7fff))
    return (m & 1) ? (-__pio2_hi) : (__pio2_hi);
  if ((m & 2) && ((ey + 120) < ex))
    z = 0.0;
  else
    z = atanl(fabsl(y / x));
  switch (m)
  {
    case 0:
      return z;

    case 1:
      return -z;

    case 2:
      return (2 * __pio2_hi) - (z - (2 * __pio2_lo));

    default:
      return (z - (2 * __pio2_lo)) - (2 * __pio2_hi);

  }

}

