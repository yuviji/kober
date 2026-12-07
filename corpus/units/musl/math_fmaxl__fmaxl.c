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
long double fmaxl(long double x, long double y)
{
  if (((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0)))
    return y;
  if (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0)))
    return x;
  if ((((sizeof(x)) == (sizeof(float))) ? ((int) (__FLOAT_BITS(x) >> 31)) : (((sizeof(x)) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(x) >> 63)) : (__signbitl(x)))) != (((sizeof(y)) == (sizeof(float))) ? ((int) (__FLOAT_BITS(y) >> 31)) : (((sizeof(y)) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(y) >> 63)) : (__signbitl(y)))))
    return (((sizeof(x)) == (sizeof(float))) ? ((int) (__FLOAT_BITS(x) >> 31)) : (((sizeof(x)) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(x) >> 63)) : (__signbitl(x)))) ? (y) : (x);
  return (x < y) ? (y) : (x);
}

