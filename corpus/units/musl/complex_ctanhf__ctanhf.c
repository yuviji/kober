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

float copysignf(float, float);
float cosf(float);
float expf(float);
float fabsf(float);
float sinf(float);
float sinhf(float);
float sqrtf(float);
float tanf(float);
float _Complex ctanhf(float _Complex z)
{
  float x;
  float y;
  float t;
  float beta;
  float s;
  float rho;
  float denom;
  uint32_t hx;
  uint32_t ix;
  x = (float) z;
  y = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  do
  {
    hx = ((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i;
  }
  while (0);
  ix = hx & 0x7fffffff;
  if (ix >= 0x7f800000)
  {
    if (ix & 0x7fffff)
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {x, (y == 0) ? (y) : (x * y)}}).__z;
    do
    {
      x = ((union 
      {
        uint32_t _i;
        float _f;
      }){hx - 0x40000000})._f;
    }
    while (0);
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {x, copysignf(0, (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) == 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(y) == 1))) ? (y) : (sinf(y) * cosf(y)))}}).__z;
  }
  if (!(((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) < 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) < (0x7ffULL << 52)) : (__fpclassifyl(y) > 1))))
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {(ix) ? (y - y) : (x), y - y}}).__z;
  if (ix >= 0x41300000)
  {
    float exp_mx = expf(-fabsf(x));
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {copysignf(1, x), (((4 * sinf(y)) * cosf(y)) * exp_mx) * exp_mx}}).__z;
  }
  t = tanf(y);
  beta = 1.0 + (t * t);
  s = sinhf(x);
  rho = sqrtf(1 + (s * s));
  denom = 1 + ((beta * s) * s);
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {((beta * rho) * s) / denom, t / denom}}).__z;
}

