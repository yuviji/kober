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
long double frexpl(long double x, int *e)
{
  union ldshape u = {x};
  int ee = u.i.se & 0x7fff;
  if (!ee)
  {
    if (x)
    {
      x = frexpl(x * 0x1p120, e);
      *e -= 120;
    }
    else
      *e = 0;
    return x;
  }
  else
    if (ee == 0x7fff)
  {
    return x;
  }
  *e = ee - 0x3ffe;
  u.i.se &= 0x8000;
  u.i.se |= 0x3ffe;
  return u.f;
}

