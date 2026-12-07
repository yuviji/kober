static const long double S1 = -0.166666666666666666671L;
static const double S2 = 0.0083333333333333332;
static const double S3 = -0.00019841269841269427;
static const double S4 = 0.0000027557319223597490;
static const double S5 = -0.000000025052108218074604;
static const double S6 = 1.6059006598854211e-10;
static const double S7 = -7.6429779983024564e-13;
static const double S8 = 2.6174587166648325e-15;
long double __sinl(long double x, long double y, int iy)
{
  long double z;
  long double r;
  long double v;
  z = x * x;
  v = z * x;
  r = S2 + (z * (S3 + (z * (S4 + (z * (S5 + (z * (S6 + (z * (S7 + (z * S8)))))))))));
  if (iy == 0)
    return x + (v * (S1 + (z * r)));
  return x - (((z * ((0.5 * y) - (v * r))) - y) - (v * S1));
}

