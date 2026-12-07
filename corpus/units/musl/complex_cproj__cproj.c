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

double copysign(double, double);
double _Complex cproj(double _Complex z)
{
  if ((((sizeof((double) z)) == (sizeof(float))) ? ((__FLOAT_BITS((double) z) & 0x7fffffff) == 0x7f800000) : (((sizeof((double) z)) == (sizeof(double))) ? ((__DOUBLE_BITS((double) z) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl((double) z) == 1))) || (((sizeof(+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1])) == (sizeof(float))) ? ((__FLOAT_BITS(+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1]) & 0x7fffffff) == 0x7f800000) : (((sizeof(+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1])) == (sizeof(double))) ? ((__DOUBLE_BITS(+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1]) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1]) == 1))))
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {__builtin_inff(), copysign(0.0, +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1])}}).__z;
  return z;
}

