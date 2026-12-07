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
long double copysignl(long double x, long double y)
{
  union ldshape ux = {x};
  union ldshape uy = {y};
  ux.i.se &= 0x7fff;
  ux.i.se |= uy.i.se & 0x8000;
  return ux.f;
}

