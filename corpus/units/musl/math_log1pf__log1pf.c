typedef unsigned int uint32_t;
typedef float float_t;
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

static const float ln2_hi = 6.9313812256e-01;
static const float ln2_lo = 9.0580006145e-06;
static const float Lg1 = 0xaaaaaa.0p-24;
static const float Lg2 = 0xccce13.0p-25;
static const float Lg3 = 0x91e9ee.0p-25;
static const float Lg4 = 0xf89e26.0p-26;
float log1pf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  float_t hfsq;
  float_t f;
  float_t c;
  float_t s;
  float_t z;
  float_t R;
  float_t w;
  float_t t1;
  float_t t2;
  float_t dk;
  uint32_t ix;
  uint32_t iu;
  int k;
  ix = u.i;
  k = 1;
  if ((ix < 0x3ed413d0) || (ix >> 31))
  {
    if (ix >= 0xbf800000)
    {
      if (x == (-1))
        return x / 0.0f;
      return (x - x) / 0.0f;
    }
    if ((ix << 1) < (0x33800000 << 1))
    {
      if ((ix & 0x7f800000) == 0)
        do
      {
        if ((sizeof(x * x)) == (sizeof(float)))
        {
          fp_force_evalf(x * x);
        }
        else
          if ((sizeof(x * x)) == (sizeof(double)))
        {
          fp_force_eval(x * x);
        }
        else
        {
          fp_force_evall(x * x);
        }
      }
      while (0);
      return x;
    }
    if (ix <= 0xbe95f619)
    {
      k = 0;
      c = 0;
      f = x;
    }
  }
  else
    if (ix >= 0x7f800000)
    return x;
  if (k)
  {
    u.f = 1 + x;
    iu = u.i;
    iu += 0x3f800000 - 0x3f3504f3;
    k = ((int) (iu >> 23)) - 0x7f;
    if (k < 25)
    {
      c = (k >= 2) ? (1 - (u.f - x)) : (x - (u.f - 1));
      c /= u.f;
    }
    else
      c = 0;
    iu = (iu & 0x007fffff) + 0x3f3504f3;
    u.i = iu;
    f = u.f - 1;
  }
  s = f / (2.0f + f);
  z = s * s;
  w = z * z;
  t1 = w * (Lg2 + (w * Lg4));
  t2 = z * (Lg1 + (w * Lg3));
  R = t2 + t1;
  hfsq = (0.5f * f) * f;
  dk = k;
  return ((((s * (hfsq + R)) + ((dk * ln2_lo) + c)) - hfsq) + f) + (dk * ln2_hi);
}

