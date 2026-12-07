typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
int __rem_pio2_large(double *, double *, int, int, int);
static const long double toint = 1.5 / 1.0842021724855044340e-19L;
static const double pio2_1 = 1.57079632679597125389e+00;
static const double pio2_2 = -1.07463465549783099519e-12;
static const double pio2_3 = 6.36831716351370313614e-25;
static const long double pio4 = 0x1.921fb54442d1846ap-1L;
static const long double invpio2 = 6.36619772367581343076e-01L;
static const long double pio2_1t = -1.07463465549719416346e-12L;
static const long double pio2_2t = 6.36831716351095013979e-25L;
static const long double pio2_3t = -2.75299651904407171810e-37L;
int __rem_pio2l(long double x, long double *y)
{
  union ldshape u;
  union ldshape uz;
  long double z;
  long double w;
  long double t;
  long double r;
  long double fn;
  double tx[3];
  double ty[2];
  int ex;
  int ey;
  int n;
  int i;
  u.f = x;
  ex = u.i.se & 0x7fff;
  if ((((u.i.se & 0x7fffU) << 16) | (u.i.m >> 48)) < ((((0x3fff + 25) << 16) | (0x921f >> 1)) | 0x8000))
  {
    fn = ((x * invpio2) + toint) - toint;
    n = ((uint32_t) ((int32_t) fn)) & 0x7fffffff;
    r = x - (fn * pio2_1);
    w = fn * pio2_1t;
    if (__builtin_expect((r - w) < (-pio4), 0))
    {
      n--;
      fn--;
      r = x - (fn * pio2_1);
      w = fn * pio2_1t;
    }
    else
      if (__builtin_expect((r - w) > pio4, 0))
    {
      n++;
      fn++;
      r = x - (fn * pio2_1);
      w = fn * pio2_1t;
    }
    y[0] = r - w;
    u.f = y[0];
    ey = u.i.se & 0x7fff;
    if ((ex - ey) > 22)
    {
      t = r;
      w = fn * pio2_2;
      r = t - w;
      w = (fn * pio2_2t) - ((t - r) - w);
      y[0] = r - w;
      u.f = y[0];
      ey = u.i.se & 0x7fff;
      if ((ex - ey) > 61)
      {
        t = r;
        w = fn * pio2_3;
        r = t - w;
        w = (fn * pio2_3t) - ((t - r) - w);
        y[0] = r - w;
      }
    }
    y[1] = (r - y[0]) - w;
    return n;
  }
  if (ex == 0x7fff)
  {
    y[0] = (y[1] = x - x);
    return 0;
  }
  uz.f = x;
  uz.i.se = 0x3fff + 23;
  z = uz.f;
  for (i = 0; i < (3 - 1); i++)
  {
    tx[i] = (double) ((int32_t) z);
    z = (z - tx[i]) * 0x1p24;
  }

  tx[i] = z;
  while (tx[i] == 0)
    i--;

  n = __rem_pio2_large(tx, ty, (ex - 0x3fff) - 23, i + 1, 2);
  w = ty[1];
  if (2 == 3)
    w += ty[2];
  r = ty[0] + w;
  w -= r - ty[0];
  if (u.i.se >> 15)
  {
    y[0] = -r;
    y[1] = -w;
    return -n;
  }
  y[0] = r;
  y[1] = w;
  return n;
}

