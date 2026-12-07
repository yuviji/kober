typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
long double expl(long double);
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
long double sinhl(long double x)
{
  union ldshape u = {x};
  unsigned int ex = u.i.se & 0x7fff;
  long double h;
  long double t;
  long double absx;
  h = 0.5;
  if (u.i.se & 0x8000)
    h = -h;
  u.i.se = ex;
  absx = u.f;
  if ((ex < (0x3fff + 13)) || ((ex == (0x3fff + 13)) && ((u.i.m >> 32) < 0xb17217f7)))
  {
    t = expm1l(absx);
    if (ex < 0x3fff)
    {
      if (ex < (0x3fff - 32))
        return x;
      return h * ((2 * t) - ((t * t) / (1 + t)));
    }
    return h * (t + (t / (t + 1)));
  }
  t = expl(0.5 * absx);
  return (h * t) * t;
}

