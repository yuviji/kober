typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
long double expm1l(long double);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
long double tanhl(long double x)
{
  union ldshape u = {x};
  unsigned int ex = u.i.se & 0x7fff;
  unsigned int sign = u.i.se & 0x8000;
  uint32_t w;
  long double t;
  u.i.se = ex;
  x = u.f;
  w = u.i.m >> 32;
  if ((ex > 0x3ffe) || ((ex == 0x3ffe) && (w > 0x8c9f53d5)))
  {
    if (ex >= (0x3fff + 5))
    {
      t = 1 + (0 / (x + 0x1p-120f));
    }
    else
    {
      t = expm1l(2 * x);
      t = 1 - (2 / (t + 2));
    }
  }
  else
    if ((ex > 0x3ffd) || ((ex == 0x3ffd) && (w > 0x82c577d4)))
  {
    t = expm1l(2 * x);
    t = t / (t + 2);
  }
  else
  {
    t = expm1l((-2) * x);
    t = (-t) / (t + 2);
  }
  return (sign) ? (-t) : (t);
}

