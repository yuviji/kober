typedef double double_t;
static const double S1 = -0x15555554cbac77.0p-55;
static const double S2 = 0x111110896efbb2.0p-59;
static const double S3 = -0x1a00f9e2cae774.0p-65;
static const double S4 = 0x16cd878c3b46a7.0p-71;
float __sindf(double x)
{
  double_t r;
  double_t s;
  double_t w;
  double_t z;
  z = x * x;
  w = z * z;
  r = S3 + (z * S4);
  s = z * x;
  return (x + (s * (S1 + (z * S2)))) + ((s * w) * r);
}

