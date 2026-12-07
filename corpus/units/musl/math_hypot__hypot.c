typedef double double_t;
double sqrt(double);
typedef unsigned long uint64_t;
static void sq(double_t *hi, double_t *lo, double x)
{
  double_t xh;
  double_t xl;
  double_t xc;
  xc = ((double_t) x) * (0x1p27 + 1);
  xh = (x - xc) + xc;
  xl = x - xh;
  *hi = ((double_t) x) * x;
  *lo = (((xh * xh) - (*hi)) + ((2 * xh) * xl)) + (xl * xl);
}

double hypot(double x, double y)
{
  union 
  {
    double f;
    uint64_t i;
  } ux = {x}, uy = {y}, ut;
  int ex;
  int ey;
  double_t hx;
  double_t lx;
  double_t hy;
  double_t ly;
  double_t z;
  ux.i &= (-1ULL) >> 1;
  uy.i &= (-1ULL) >> 1;
  if (ux.i < uy.i)
  {
    ut = ux;
    ux = uy;
    uy = ut;
  }
  ex = ux.i >> 52;
  ey = uy.i >> 52;
  x = ux.f;
  y = uy.f;
  if (ey == 0x7ff)
    return y;
  if ((ex == 0x7ff) || (uy.i == 0))
    return x;
  if ((ex - ey) > 64)
    return x + y;
  z = 1;
  if (ex > (0x3ff + 510))
  {
    z = 0x1p700;
    x *= 0x1p-700;
    y *= 0x1p-700;
  }
  else
    if (ey < (0x3ff - 450))
  {
    z = 0x1p-700;
    x *= 0x1p700;
    y *= 0x1p700;
  }
  sq(&hx, &lx, x);
  sq(&hy, &ly, y);
  return z * sqrt(((ly + lx) + hy) + hx);
}

