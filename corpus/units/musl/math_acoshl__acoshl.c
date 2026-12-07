typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
long double logl(long double);
long double log1pl(long double);
long double sqrtl(long double);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
long double acoshl(long double x)
{
  union ldshape u = {x};
  int e = u.i.se;
  if (e < (0x3fff + 1))
    return log1pl((x - 1) + sqrtl(((x - 1) * (x - 1)) + (2 * (x - 1))));
  if (e < (0x3fff + 32))
    return logl((2 * x) - (1 / (x + sqrtl((x * x) - 1))));
  if (e & 0x8000)
    return (x - x) / (x - x);
  return logl(x) + 0.693147180559945309417232121458176568L;
}

