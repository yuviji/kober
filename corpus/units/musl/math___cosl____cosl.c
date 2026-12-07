static const long double C1 = 0.0416666666666666666136L;
static const double C2 = -0.0013888888888888874;
static const double C3 = 0.000024801587301571716;
static const double C4 = -0.00000027557319215507120;
static const double C5 = 0.0000000020876754400407278;
static const double C6 = -1.1470297442401303e-11;
static const double C7 = 4.7383039476436467e-14;
long double __cosl(long double x, long double y)
{
  long double hz;
  long double z;
  long double r;
  long double w;
  z = x * x;
  r = z * (C1 + (z * (C2 + (z * (C3 + (z * (C4 + (z * (C5 + (z * (C6 + (z * C7))))))))))));
  hz = 0.5 * z;
  w = 1.0 - hz;
  return w + (((1.0 - w) - hz) + ((z * r) - (x * y)));
}

