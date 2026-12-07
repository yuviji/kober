typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
int __fpclassifyl(long double);
inline static unsigned int __FLOAT_BITS(float __f)
{
  union 
  {
    float __f;
    unsigned int __i;
  } __u;
  __u.__f = __f;
  return __u.__i;
}

inline static unsigned long long __DOUBLE_BITS(double __f)
{
  union 
  {
    double __f;
    unsigned long long __i;
  } __u;
  __u.__f = __f;
  return __u.__i;
}

union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
long double fmodl(long double x, long double y)
{
  union ldshape ux = {x};
  union ldshape uy = {y};
  int ex = ux.i.se & 0x7fff;
  int ey = uy.i.se & 0x7fff;
  int sx = ux.i.se & 0x8000;
  if (((y == 0) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0)))) || (ex == 0x7fff))
    return (x * y) / (x * y);
  ux.i.se = ex;
  uy.i.se = ey;
  if (ux.f <= uy.f)
  {
    if (ux.f == uy.f)
      return 0 * x;
    return x;
  }
  if (!ex)
  {
    ux.f *= 0x1p120f;
    ex = ux.i.se - 120;
  }
  if (!ey)
  {
    uy.f *= 0x1p120f;
    ey = uy.i.se - 120;
  }
  uint64_t i;
  uint64_t mx;
  uint64_t my;
  mx = ux.i.m;
  my = uy.i.m;
  for (; ex > ey; ex--)
  {
    i = mx - my;
    if (mx >= my)
    {
      if (i == 0)
        return 0 * x;
      mx = 2 * i;
    }
    else
      if ((2 * mx) < mx)
    {
      mx = (2 * mx) - my;
    }
    else
    {
      mx = 2 * mx;
    }
  }

  i = mx - my;
  if (mx >= my)
  {
    if (i == 0)
      return 0 * x;
    mx = i;
  }
  for (; (mx >> 63) == 0; mx *= 2, ex--)
    ;

  ux.i.m = mx;
  if (ex <= 0)
  {
    ux.i.se = (ex + 120) | sx;
    ux.f *= 0x1p-120f;
  }
  else
    ux.i.se = ex | sx;
  return ux.f;
}

