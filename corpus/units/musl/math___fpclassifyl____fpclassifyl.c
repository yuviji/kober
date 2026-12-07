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
int __fpclassifyl(long double x)
{
  union ldshape u = {x};
  int e = u.i.se & 0x7fff;
  int msb = u.i.m >> 63;
  if ((!e) && (!msb))
    return (u.i.m) ? (3) : (2);
  if (e == 0x7fff)
  {
    if ((1234 == 1234) && (!msb))
      return 0;
    return (u.i.m << 1) ? (0) : (1);
  }
  if (!msb)
    return 0;
  return 4;
}

