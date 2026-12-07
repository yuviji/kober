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

float rintf(float);
float scalbnf(float, int);
float scalbf(float x, float fn)
{
  if ((((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0))) || (((sizeof(fn)) == (sizeof(float))) ? ((__FLOAT_BITS(fn) & 0x7fffffff) > 0x7f800000) : (((sizeof(fn)) == (sizeof(double))) ? ((__DOUBLE_BITS(fn) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(fn) == 0))))
    return x * fn;
  if (!(((sizeof(fn)) == (sizeof(float))) ? ((__FLOAT_BITS(fn) & 0x7fffffff) < 0x7f800000) : (((sizeof(fn)) == (sizeof(double))) ? ((__DOUBLE_BITS(fn) & ((-1ULL) >> 1)) < (0x7ffULL << 52)) : (__fpclassifyl(fn) > 1))))
  {
    if (fn > 0.0f)
      return x * fn;
    else
      return x / (-fn);
  }
  if (rintf(fn) != fn)
    return (fn - fn) / (fn - fn);
  if (fn > 65000.0f)
    return scalbnf(x, 65000);
  if ((-fn) > 65000.0f)
    return scalbnf(x, -65000);
  return scalbnf(x, (int) fn);
}

