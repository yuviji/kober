typedef unsigned int uint32_t;
typedef float float_t;
float sqrtf(float);
static const float pio2_hi = 1.5707962513e+00;
static const float pio2_lo = 7.5497894159e-08;
static const float pS0 = 1.6666586697e-01;
static const float pS1 = -4.2743422091e-02;
static const float pS2 = -8.6563630030e-03;
static const float qS1 = -7.0662963390e-01;
static float R(float z)
{
  float_t p;
  float_t q;
  p = z * (pS0 + (z * (pS1 + (z * pS2))));
  q = 1.0f + (z * qS1);
  return p / q;
}

float acosf(float x)
{
  float z;
  float w;
  float s;
  float c;
  float df;
  uint32_t hx;
  uint32_t ix;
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
  if (ix >= 0x3f800000)
  {
    if (ix == 0x3f800000)
    {
      if (hx >> 31)
        return (2 * pio2_hi) + 0x1p-120f;
      return 0;
    }
    return 0 / (x - x);
  }
  if (ix < 0x3f000000)
  {
    if (ix <= 0x32800000)
      return pio2_hi + 0x1p-120f;
    return pio2_hi - (x - (pio2_lo - (x * R(x * x))));
  }
  if (hx >> 31)
  {
    z = (1 + x) * 0.5f;
    s = sqrtf(z);
    w = (R(z) * s) - pio2_lo;
    return 2 * (pio2_hi - (s + w));
  }
  z = (1 - x) * 0.5f;
  s = sqrtf(z);
  do
  {
    hx = ((union 
    {
      float _f;
      uint32_t _i;
    }){s})._i;
  }
  while (0);
  do
  {
    df = ((union 
    {
      uint32_t _i;
      float _f;
    }){hx & 0xfffff000})._f;
  }
  while (0);
  c = (z - (df * df)) / (s + df);
  w = (R(z) * s) + c;
  return 2 * (df + w);
}

