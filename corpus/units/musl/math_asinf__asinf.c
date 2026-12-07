typedef unsigned int uint32_t;
typedef float float_t;
float fabsf(float);
double sqrt(double);
static const double pio2 = 1.570796326794896558e+00;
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

float asinf(float x)
{
  double s;
  float z;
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
      return (x * pio2) + 0x1p-120f;
    return 0 / (x - x);
  }
  if (ix < 0x3f000000)
  {
    if ((ix < 0x39800000) && (ix >= 0x00800000))
      return x;
    return x + (x * R(x * x));
  }
  z = (1 - fabsf(x)) * 0.5f;
  s = sqrt(z);
  x = pio2 - (2 * (s + (s * R(z))));
  if (hx >> 31)
    return -x;
  return x;
}

