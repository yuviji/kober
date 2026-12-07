typedef double double_t;
static const double C0 = -0x1ffffffd0c5e81.0p-54;
static const double C1 = 0x155553e1053a42.0p-57;
static const double C2 = -0x16c087e80f1e27.0p-62;
static const double C3 = 0x199342e0ee5069.0p-68;
float __cosdf(double x)
{
  double_t r;
  double_t w;
  double_t z;
  z = x * x;
  w = z * z;
  r = C2 + (z * C3);
  return ((1.0 + (z * C0)) + (w * C1)) + ((w * z) * r);
}

