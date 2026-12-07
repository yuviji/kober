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

float nextafterf(float x, float y)
{
  union 
  {
    float f;
    uint32_t i;
  } ux = {x}, uy = {y};
  uint32_t ax;
  uint32_t ay;
  uint32_t e;
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0))))
    return x + y;
  if (ux.i == uy.i)
    return y;
  ax = ux.i & 0x7fffffff;
  ay = uy.i & 0x7fffffff;
  if (ax == 0)
  {
    if (ay == 0)
      return y;
    ux.i = (uy.i & 0x80000000) | 1;
  }
  else
    if ((ax > ay) || ((ux.i ^ uy.i) & 0x80000000))
    ux.i--;
  else
    ux.i++;
  e = ux.i & 0x7f800000;
  if (e == 0x7f800000)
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

