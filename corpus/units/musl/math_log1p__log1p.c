typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef double double_t;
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

static const double ln2_hi = 6.93147180369123816490e-01;
static const double ln2_lo = 1.90821492927058770002e-10;
static const double Lg1 = 6.666666666666735130e-01;
static const double Lg2 = 3.999999999940941908e-01;
static const double Lg3 = 2.857142874366239149e-01;
static const double Lg4 = 2.222219843214978396e-01;
static const double Lg5 = 1.818357216161805012e-01;
static const double Lg6 = 1.531383769920937332e-01;
static const double Lg7 = 1.479819860511658591e-01;
double log1p(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  double_t hfsq;
  double_t f;
  double_t c;
  double_t s;
  double_t z;
  double_t R;
  double_t w;
  double_t t1;
  double_t t2;
  double_t dk;
  uint32_t hx;
  uint32_t hu;
  int k;
  hx = u.i >> 32;
  k = 1;
  if ((hx < 0x3fda827a) || (hx >> 31))
  {
    if (hx >= 0xbff00000)
    {
      if (x == (-1))
        return x / 0.0;
      return (x - x) / 0.0;
    }
    if ((hx << 1) < (0x3ca00000 << 1))
    {
      if ((hx & 0x7ff00000) == 0)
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
    if (hx <= 0xbfd2bec4)
    {
      k = 0;
      c = 0;
      f = x;
    }
  }
  else
    if (hx >= 0x7ff00000)
    return x;
  if (k)
  {
    u.f = 1 + x;
    hu = u.i >> 32;
    hu += 0x3ff00000 - 0x3fe6a09e;
    k = ((int) (hu >> 20)) - 0x3ff;
    if (k < 54)
    {
      c = (k >= 2) ? (1 - (u.f - x)) : (x - (u.f - 1));
      c /= u.f;
    }
    else
      c = 0;
    hu = (hu & 0x000fffff) + 0x3fe6a09e;
    u.i = (((uint64_t) hu) << 32) | (u.i & 0xffffffff);
    f = u.f - 1;
  }
  hfsq = (0.5 * f) * f;
  s = f / (2.0 + f);
  z = s * s;
  w = z * z;
  t1 = w * (Lg2 + (w * (Lg4 + (w * Lg6))));
  t2 = z * (Lg1 + (w * (Lg3 + (w * (Lg5 + (w * Lg7))))));
  R = t2 + t1;
  dk = k;
  return ((((s * (hfsq + R)) + ((dk * ln2_lo) + c)) - hfsq) + f) + (dk * ln2_hi);
}

