typedef unsigned short uint16_t;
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
int __rem_pio2l(long double, long double *);
long double __sinl(long double, long double, int);
long double __cosl(long double, long double);
long double cosl(long double x)
{
  union ldshape u = {x};
  unsigned int n;
  long double y[2];
  long double hi;
  long double lo;
  u.i.se &= 0x7fff;
  if (u.i.se == 0x7fff)
    return x - x;
  x = u.f;
  if (x < 0.78539816339744830962)
  {
    if (u.i.se < (0x3fff - 64))
      return 1.0 + x;
    return __cosl(x, 0);
  }
  n = __rem_pio2l(x, y);
  hi = y[0];
  lo = y[1];
  switch (n & 3)
  {
    case 0:
      return __cosl(hi, lo);

    case 1:
      return -__sinl(hi, lo, 1);

    case 2:
      return -__cosl(hi, lo);

    case 3:

    default:
      return __sinl(hi, lo, 1);

  }

}

