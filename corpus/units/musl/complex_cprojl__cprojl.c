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

long double copysignl(long double, long double);
long double _Complex cprojl(long double _Complex z)
{
  if ((((sizeof((long double) z)) == (sizeof(float))) ? ((__FLOAT_BITS((long double) z) & 0x7fffffff) == 0x7f800000) : (((sizeof((long double) z)) == (sizeof(double))) ? ((__DOUBLE_BITS((long double) z) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl((long double) z) == 1))) || (((sizeof(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])) == (sizeof(float))) ? ((__FLOAT_BITS(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]) & 0x7fffffff) == 0x7f800000) : (((sizeof(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])) == (sizeof(double))) ? ((__DOUBLE_BITS(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]) == 1))))
    return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {__builtin_inff(), copysignl(0.0, +((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])}}).__z;
  return z;
}

