long double _Complex cacosl(long double _Complex);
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
long double _Complex cacoshl(long double _Complex z)
{
  int zineg = ((sizeof(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])) == (sizeof(float))) ? ((int) (__FLOAT_BITS(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]) >> 31)) : (((sizeof(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]) >> 63)) : (__signbitl(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])));
  z = cacosl(z);
  if (zineg)
    return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1], -((long double) z)}}).__z;
  else
    return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {-(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]), (long double) z}}).__z;
}

