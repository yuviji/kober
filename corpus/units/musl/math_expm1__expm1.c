typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef double double_t;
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

inline static void fp_force_evalf(float x)
{
  volatile float y;
  y = x;
}

inline static void fp_force_eval(double x)
{
  volatile double y;
  y = x;
}

inline static void fp_force_evall(long double x)
{
  volatile long double y;
  y = x;
}

static const double o_threshold = 7.09782712893383973096e+02;
static const double ln2_hi = 6.93147180369123816490e-01;
static const double ln2_lo = 1.90821492927058770002e-10;
static const double invln2 = 1.44269504088896338700e+00;
static const double Q1 = -3.33333333333331316428e-02;
static const double Q2 = 1.58730158725481460165e-03;
static const double Q3 = -7.93650757867487942473e-05;
static const double Q4 = 4.00821782732936239552e-06;
static const double Q5 = -2.01099218183624371326e-07;
double expm1(double x)
{
  double_t y;
  double_t hi;
  double_t lo;
  double_t c;
  double_t t;
  double_t e;
  double_t hxs;
  double_t hfx;
  double_t r1;
  double_t twopk;
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  uint32_t hx = (u.i >> 32) & 0x7fffffff;
  int k;
  int sign = u.i >> 63;
  if (hx >= 0x4043687A)
  {
    if (((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) > 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(x) == 0)))
      return x;
    if (sign)
      return -1;
    if (x > o_threshold)
    {
      x *= 0x1p1023;
      return x;
    }
  }
  if (hx > 0x3fd62e42)
  {
    if (hx < 0x3FF0A2B2)
    {
      if (!sign)
      {
        hi = x - ln2_hi;
        lo = ln2_lo;
        k = 1;
      }
      else
      {
        hi = x + ln2_hi;
        lo = -ln2_lo;
        k = -1;
      }
    }
    else
    {
      k = (invln2 * x) + ((sign) ? (-0.5) : (0.5));
      t = k;
      hi = x - (t * ln2_hi);
      lo = t * ln2_lo;
    }
    x = hi - lo;
    c = (hi - x) - lo;
  }
  else
    if (hx < 0x3c900000)
  {
    if (hx < 0x00100000)
      do
    {
      if ((sizeof((float) x)) == (sizeof(float)))
      {
        fp_force_evalf((float) x);
      }
      else
        if ((sizeof((float) x)) == (sizeof(double)))
      {
        fp_force_eval((float) x);
      }
      else
      {
        fp_force_evall((float) x);
      }
    }
    while (0);
    return x;
  }
  else
    k = 0;
  hfx = 0.5 * x;
  hxs = x * hfx;
  r1 = 1.0 + (hxs * (Q1 + (hxs * (Q2 + (hxs * (Q3 + (hxs * (Q4 + (hxs * Q5)))))))));
  t = 3.0 - (r1 * hfx);
  e = hxs * ((r1 - t) / (6.0 - (x * t)));
  if (k == 0)
    return x - ((x * e) - hxs);
  e = (x * (e - c)) - c;
  e -= hxs;
  if (k == (-1))
    return (0.5 * (x - e)) - 0.5;
  if (k == 1)
  {
    if (x < (-0.25))
      return (-2.0) * (e - (x + 0.5));
    return 1.0 + (2.0 * (x - e));
  }
  u.i = ((uint64_t) (0x3ff + k)) << 52;
  twopk = u.f;
  if ((k < 0) || (k > 56))
  {
    y = (x - e) + 1.0;
    if (k == 1024)
      y = (y * 2.0) * 0x1p1023;
    else
      y = y * twopk;
    return y - 1.0;
  }
  u.i = ((uint64_t) (0x3ff - k)) << 52;
  if (k < 20)
    y = ((x - e) + (1 - u.f)) * twopk;
  else
    y = ((x - (e + u.f)) + 1) * twopk;
  return y;
}

