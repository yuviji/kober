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
double copysign(double, double);
double fabs(double);
double hypot(double, double);
double sqrt(double);
double _Complex csqrt(double _Complex z)
{
  double _Complex result;
  double a;
  double b;
  double t;
  int scale;
  a = (double) z;
  b = +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1];
  if (z == 0)
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {0, b}}).__z;
  if (((sizeof(b)) == (sizeof(float))) ? ((__FLOAT_BITS(b) & 0x7fffffff) == 0x7f800000) : (((sizeof(b)) == (sizeof(double))) ? ((__DOUBLE_BITS(b) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(b) == 1)))
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {__builtin_inff(), b}}).__z;
  if (((sizeof(a)) == (sizeof(float))) ? ((__FLOAT_BITS(a) & 0x7fffffff) > 0x7f800000) : (((sizeof(a)) == (sizeof(double))) ? ((__DOUBLE_BITS(a) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(a) == 0)))
  {
    t = (b - b) / (b - b);
    return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {a, t}}).__z;
  }
  if (((sizeof(a)) == (sizeof(float))) ? ((__FLOAT_BITS(a) & 0x7fffffff) == 0x7f800000) : (((sizeof(a)) == (sizeof(double))) ? ((__DOUBLE_BITS(a) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(a) == 1)))
  {
    if (((sizeof(a)) == (sizeof(float))) ? ((int) (__FLOAT_BITS(a) >> 31)) : (((sizeof(a)) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(a) >> 63)) : (__signbitl(a))))
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {fabs(b - b), copysign(a, b)}}).__z;
    else
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {a, copysign(b - b, b)}}).__z;
  }
  if ((fabs(a) >= 0x1.a827999fcef32p+1022) || (fabs(b) >= 0x1.a827999fcef32p+1022))
  {
    a *= 0.25;
    b *= 0.25;
    scale = 1;
  }
  else
  {
    scale = 0;
  }
  if (a >= 0)
  {
    t = sqrt((a + hypot(a, b)) * 0.5);
    result = ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {t, b / (2 * t)}}).__z;
  }
  else
  {
    t = sqrt(((-a) + hypot(a, b)) * 0.5);
    result = ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {fabs(b) / (2 * t), copysign(t, b)}}).__z;
  }
  if (scale)
    result *= 2;
  return result;
}

