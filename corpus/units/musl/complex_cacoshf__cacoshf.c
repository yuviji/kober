float _Complex cacosf(float _Complex);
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
float _Complex cacoshf(float _Complex z)
{
  int zineg = ((sizeof(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])) == (sizeof(float))) ? ((int) (__FLOAT_BITS(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]) >> 31)) : (((sizeof(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])) == (sizeof(double))) ? ((int) (__DOUBLE_BITS(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]) >> 63)) : (__signbitl(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])));
  z = cacosf(z);
  if (zineg)
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1], -((float) z)}}).__z;
  else
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {-(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]), (float) z}}).__z;
}

