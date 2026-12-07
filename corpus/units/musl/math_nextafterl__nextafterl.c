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

long double nextafterl(long double x, long double y)
{
  union ldshape ux;
  union ldshape uy;
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0))))
    return x + y;
  if (x == y)
    return y;
  ux.f = x;
  if (x == 0)
  {
    uy.f = y;
    ux.i.m = 1;
    ux.i.se = uy.i.se & 0x8000;
  }
  else
    if ((x < y) == (!(ux.i.se & 0x8000)))
  {
    ux.i.m++;
    if ((ux.i.m << 1) == 0)
    {
      ux.i.m = 1ULL << 63;
      ux.i.se++;
    }
  }
  else
  {
    if ((ux.i.m << 1) == 0)
    {
      ux.i.se--;
      if (ux.i.se)
        ux.i.m = 0;
    }
    ux.i.m--;
  }
  if ((ux.i.se & 0x7fff) == 0x7fff)
    return x + x;
  if ((ux.i.se & 0x7fff) == 0)
    do
  {
    if ((sizeof((x * x) + (ux.f * ux.f))) == (sizeof(float)))
    {
      fp_force_evalf((x * x) + (ux.f * ux.f));
    }
    else
      if ((sizeof((x * x) + (ux.f * ux.f))) == (sizeof(double)))
    {
      fp_force_eval((x * x) + (ux.f * ux.f));
    }
    else
    {
      fp_force_evall((x * x) + (ux.f * ux.f));
    }
  }
  while (0);
  return ux.f;
}

