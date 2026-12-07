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
static const long double toint = 1 / 1.0842021724855044340e-19L;
long double rintl(long double x)
{
  union ldshape u = {x};
  int e = u.i.se & 0x7fff;
  int s = u.i.se >> 15;
  long double y;
  if (e >= ((0x3fff + 64) - 1))
    return x;
  if (s)
    y = (x - toint) + toint;
  else
    y = (x + toint) - toint;
  if (y == 0)
    return 0 * x;
  return y;
}

