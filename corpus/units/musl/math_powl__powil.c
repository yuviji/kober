long double frexpl(long double, int *);
static const long double MAXLOGL = 1.1356523406294143949492E4L;
static const long double MINLOGL = -1.13994985314888605586758E4L;
static const long double LOGE2L = 6.9314718055994530941723E-1L;
static const long double huge = 0x1p10000L;
static const volatile long double twom10000 = 0x1p-10000L;
long double powil(long double x, int nn)
{
  long double ww;
  long double y;
  long double s;
  int n;
  int e;
  int sign;
  int lx;
  if (nn == 0)
    return 1.0;
  if (nn < 0)
  {
    sign = -1;
    n = -nn;
  }
  else
  {
    sign = 1;
    n = nn;
  }
  s = x;
  s = frexpl(s, &lx);
  e = (lx - 1) * n;
  if (((e == 0) || (e > 64)) || (e < (-64)))
  {
    s = (s - 7.0710678118654752e-1L) / (s + 7.0710678118654752e-1L);
    s = ((((2.9142135623730950L * s) - 0.5) + lx) * nn) * LOGE2L;
  }
  else
  {
    s = LOGE2L * e;
  }
  if (s > MAXLOGL)
    return huge * huge;
  if (s < MINLOGL)
    return twom10000 * twom10000;
  if (s < ((-MAXLOGL) + 2.0))
  {
    x = 1.0 / x;
    sign = -sign;
  }
  if (n & 1)
    y = x;
  else
    y = 1.0;
  ww = x;
  n >>= 1;
  while (n)
  {
    ww = ww * ww;
    if (n & 1)
      y *= ww;
    n >>= 1;
  }

  if (sign < 0)
    y = 1.0 / y;
  return y;
}

