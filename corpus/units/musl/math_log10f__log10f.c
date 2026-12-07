typedef float float_t;
typedef unsigned int uint32_t;
static const float ivln10hi = 4.3432617188e-01;
static const float ivln10lo = -3.1689971365e-05;
static const float log10_2hi = 3.0102920532e-01;
static const float log10_2lo = 7.9034151668e-07;
static const float Lg1 = 0xaaaaaa.0p-24;
static const float Lg2 = 0xccce13.0p-25;
static const float Lg3 = 0x91e9ee.0p-25;
static const float Lg4 = 0xf89e26.0p-26;
float log10f(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  float_t hfsq;
  float_t f;
  float_t s;
  float_t z;
  float_t R;
  float_t w;
  float_t t1;
  float_t t2;
  float_t dk;
  float_t hi;
  float_t lo;
  uint32_t ix;
  int k;
  ix = u.i;
  k = 0;
  if ((ix < 0x00800000) || (ix >> 31))
  {
    if ((ix << 1) == 0)
      return (-1) / (x * x);
    if (ix >> 31)
      return (x - x) / 0.0f;
    k -= 25;
    x *= 0x1p25f;
    u.f = x;
    ix = u.i;
  }
  else
    if (ix >= 0x7f800000)
  {
    return x;
  }
  else
    if (ix == 0x3f800000)
    return 0;
  ix += 0x3f800000 - 0x3f3504f3;
  k += ((int) (ix >> 23)) - 0x7f;
  ix = (ix & 0x007fffff) + 0x3f3504f3;
  u.i = ix;
  x = u.f;
  f = x - 1.0f;
  s = f / (2.0f + f);
  z = s * s;
  w = z * z;
  t1 = w * (Lg2 + (w * Lg4));
  t2 = z * (Lg1 + (w * Lg3));
  R = t2 + t1;
  hfsq = (0.5f * f) * f;
  hi = f - hfsq;
  u.f = hi;
  u.i &= 0xfffff000;
  hi = u.f;
  lo = ((f - hi) - hfsq) + (s * (hfsq + R));
  dk = k;
  return ((((dk * log10_2lo) + ((lo + hi) * ivln10lo)) + (lo * ivln10hi)) + (hi * ivln10hi)) + (dk * log10_2hi);
}

