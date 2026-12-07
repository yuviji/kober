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

int __signbitl(long double);
float copysignf(float, float);
float fabsf(float);
double hypot(double, double);
double sqrt(double);
float _Complex csqrtf(float _Complex z)
{
  float a = (float) z;
  float b = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  double t;
  if (z == 0)
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {0, b}}).__z;
  if (((sizeof(b)) == (sizeof(float))) ? ((__FLOAT_BITS(b) & 0x7fffffff) == 0x7f800000) : (((sizeof(b)) == (sizeof(double))) ? ((__DOUBLE_BITS(b) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(b) == 1)))
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {__builtin_inff(), b}}).__z;
  if (((sizeof(a)) == (sizeof(float))) ? ((__FLOAT_BITS(a) & 0x7fffffff) > 0x7f800000) : (((sizeof(a)) == (sizeof(double))) ? ((__DOUBLE_BITS(a) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(a) == 0)))
  {
    t = (b - b) / (b - b);
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {a, t}}).__z;
  }
  if (((sizeof(a)) == (sizeof(float))) ? ((__FLOAT_BITS(a) & 0x7fffffff) == 0x7f800000) : (((sizeof(a)) == (sizeof(double))) ? ((__DOUBLE_BITS(a) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(a) == 1)))
  {
    if (((sizeof(a)) == (sizeof(float))) ? ((int) (__FLOAT_BITS(a) >> 31)) : (((sizeof(a)) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(a) >> 63)) : (__signbitl(a))))
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {fabsf(b - b), copysignf(a, b)}}).__z;
    else
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {a, copysignf(b - b, b)}}).__z;
  }
  if (a >= 0)
  {
    t = sqrt((a + hypot(a, b)) * 0.5);
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {t, b / (2.0 * t)}}).__z;
  }
  else
  {
    t = sqrt(((-a) + hypot(a, b)) * 0.5);
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {fabsf(b) / (2.0 * t), copysignf(t, b)}}).__z;
  }
}

