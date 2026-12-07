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

union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
static const long double toint = 1 / 1.0842021724855044340e-19L;
long double modfl(long double x, long double *iptr)
{
  union ldshape u = {x};
  int e = (u.i.se & 0x7fff) - 0x3fff;
  int s = u.i.se >> 15;
  long double absx;
  long double y;
  if (e >= (64 - 1))
  {
    *iptr = x;
    if (((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0)))
      return x;
    return (s) ? (-0.0) : (0.0);
  }
  if (e < 0)
  {
    *iptr = (s) ? (-0.0) : (0.0);
    return x;
  }
  absx = (s) ? (-x) : (x);
  y = ((absx + toint) - toint) - absx;
  if (y == 0)
  {
    *iptr = x;
    return (s) ? (-0.0) : (0.0);
  }
  if (y > 0)
    y -= 1;
  if (s)
    y = -y;
  *iptr = x + y;
  return -y;
}

