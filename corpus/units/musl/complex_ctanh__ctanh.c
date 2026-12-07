typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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
double cos(double);
double exp(double);
double fabs(double);
double sin(double);
double sinh(double);
double sqrt(double);
double tan(double);
double _Complex ctanh(double _Complex z)
{
  double x;
  double y;
  double t;
  double beta;
  double s;
  double rho;
  double denom;
  uint32_t hx;
  uint32_t ix;
  uint32_t lx;
  x = (double) z;
  y = +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1];
  do
  {
    uint64_t __u = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i;
    hx = __u >> 32;
    lx = (uint32_t) __u;
  }
  while (0);
  ix = hx & 0x7fffffff;
  if (ix >= 0x7ff00000)
  {
    if ((ix & 0xfffff) | lx)
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {x, (y == 0) ? (y) : (x * y)}}).__z;
    do
    {
      x = ((union 
      {
        uint64_t _i;
        double _f;
      }){(((uint64_t) (hx - 0x40000000)) << 32) | ((uint32_t) ((uint32_t) ((union 
      {
        double _f;
        uint64_t _i;
      }){x})._i))})._f;
    }
    while (0);
    return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {x, copysign(0, (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) == 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(y) == 1))) ? (y) : (sin(y) * cos(y)))}}).__z;
  }
  if (!(((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) < 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) < (0x7ffULL << 52)) : (__fpclassifyl(y) > 1))))
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {(x) ? (y - y) : (x), y - y}}).__z;
  if (ix >= 0x40360000)
  {
    double exp_mx = exp(-fabs(x));
    return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {copysign(1, x), (((4 * sin(y)) * cos(y)) * exp_mx) * exp_mx}}).__z;
  }
  t = tan(y);
  beta = 1.0 + (t * t);
  s = sinh(x);
  rho = sqrt(1 + (s * s));
  denom = 1 + ((beta * s) * s);
  return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {((beta * rho) * s) / denom, t / denom}}).__z;
}

