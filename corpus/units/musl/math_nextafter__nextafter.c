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

double nextafter(double x, double y)
{
  union 
  {
    double f;
    uint64_t i;
  } ux = {x}, uy = {y};
  uint64_t ax;
  uint64_t ay;
  int e;
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0))))
    return x + y;
  if (ux.i == uy.i)
    return y;
  ax = ux.i & ((-1ULL) / 2);
  ay = uy.i & ((-1ULL) / 2);
  if (ax == 0)
  {
    if (ay == 0)
      return y;
    ux.i = (uy.i & (1ULL << 63)) | 1;
  }
  else
    if ((ax > ay) || ((ux.i ^ uy.i) & (1ULL << 63)))
    ux.i--;
  else
    ux.i++;
  e = (ux.i >> 52) & 0x7ff;
  if (e == 0x7ff)
    do
  {
    if ((sizeof(x + x)) == (sizeof(float)))
    {
      fp_force_evalf(x + x);
    }
    else
      if ((sizeof(x + x)) == (sizeof(double)))
    {
      fp_force_eval(x + x);
    }
    else
    {
      fp_force_evall(x + x);
    }
  }
  while (0);
  if (e == 0)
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

