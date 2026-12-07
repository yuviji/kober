typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef double double_t;
double sqrt(double);
static const double pio2_hi = 1.57079632679489655800e+00;
static const double pio2_lo = 6.12323399573676603587e-17;
static const double pS0 = 1.66666666666666657415e-01;
static const double pS1 = -3.25565818622400915405e-01;
static const double pS2 = 2.01212532134862925881e-01;
static const double pS3 = -4.00555345006794114027e-02;
static const double pS4 = 7.91534994289814532176e-04;
static const double pS5 = 3.47933107596021167570e-05;
static const double qS1 = -2.40339491173441421878e+00;
static const double qS2 = 2.02094576023350569471e+00;
static const double qS3 = -6.88283971605453293030e-01;
static const double qS4 = 7.70381505559019352791e-02;
static double R(double z)
{
  double_t p;
  double_t q;
  p = z * (pS0 + (z * (pS1 + (z * (pS2 + (z * (pS3 + (z * (pS4 + (z * pS5))))))))));
  q = 1.0 + (z * (qS1 + (z * (qS2 + (z * (qS3 + (z * qS4)))))));
  return p / q;
}

double acos(double x)
{
  double z;
  double w;
  double s;
  double c;
  double df;
  uint32_t hx;
  uint32_t ix;
  do
  {
    hx = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i >> 32;
  }
  while (0);
  ix = hx & 0x7fffffff;
  if (ix >= 0x3ff00000)
  {
    uint32_t lx;
    do
    {
      lx = (uint32_t) ((union 
      {
        double _f;
        uint64_t _i;
      }){x})._i;
    }
    while (0);
    if (((ix - 0x3ff00000) | lx) == 0)
    {
      if (hx >> 31)
        return (2 * pio2_hi) + 0x1p-120f;
      return 0;
    }
    return 0 / (x - x);
  }
  if (ix < 0x3fe00000)
  {
    if (ix <= 0x3c600000)
      return pio2_hi + 0x1p-120f;
    return pio2_hi - (x - (pio2_lo - (x * R(x * x))));
  }
  if (hx >> 31)
  {
    z = (1.0 + x) * 0.5;
    s = sqrt(z);
    w = (R(z) * s) - pio2_lo;
    return 2 * (pio2_hi - (s + w));
  }
  z = (1.0 - x) * 0.5;
  s = sqrt(z);
  df = s;
  do
  {
    df = ((union 
    {
      uint64_t _i;
      double _f;
    }){(((uint64_t) (((union 
    {
      double _f;
      uint64_t _i;
    }){df})._i >> 32)) << 32) | ((uint32_t) 0)})._f;
  }
  while (0);
  c = (z - (df * df)) / (s + df);
  w = (R(z) * s) + c;
  return 2 * (df + w);
}

