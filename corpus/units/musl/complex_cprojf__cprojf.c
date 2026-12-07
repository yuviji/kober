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

float copysignf(float, float);
float _Complex cprojf(float _Complex z)
{
  if ((((sizeof((float) z)) == (sizeof(float))) ? ((__FLOAT_BITS((float) z) & 0x7fffffff) == 0x7f800000) : (((sizeof((float) z)) == (sizeof(double))) ? ((__DOUBLE_BITS((float) z) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl((float) z) == 1))) || (((sizeof(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])) == (sizeof(float))) ? ((__FLOAT_BITS(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]) & 0x7fffffff) == 0x7f800000) : (((sizeof(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])) == (sizeof(double))) ? ((__DOUBLE_BITS(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]) == 1))))
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {__builtin_inff(), copysignf(0.0, +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])}}).__z;
  return z;
}

