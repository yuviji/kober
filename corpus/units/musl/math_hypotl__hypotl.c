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
static void sq(long double *hi, long double *lo, long double x)
{
  long double xh;
  long double xl;
  long double xc;
  xc = x * (0x1p32L + 1);
  xh = (x - xc) + xc;
  xl = x - xh;
  *hi = x * x;
  *lo = (((xh * xh) - (*hi)) + ((2 * xh) * xl)) + (xl * xl);
}

long double hypotl(long double x, long double y)
{
  union ldshape ux = {x};
  union ldshape uy = {y};
  int ex;
  int ey;
  long double hx;
  long double lx;
  long double hy;
  long double ly;
  long double z;
  ux.i.se &= 0x7fff;
  uy.i.se &= 0x7fff;
  if (ux.i.se < uy.i.se)
  {
    ex = uy.i.se;
    ey = ux.i.se;
    x = uy.f;
    y = ux.f;
  }
  else
  {
    ex = ux.i.se;
    ey = uy.i.se;
    x = ux.f;
    y = uy.f;
  }
  if ((ex == 0x7fff) && (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) == 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) == (0x7ffULL << 52)) : (__fpclassifyl(y) == 1))))
    return y;
  if ((ex == 0x7fff) || (y == 0))
    return x;
  if ((ex - ey) > 64)
    return x + y;
  z = 1;
  if (ex > (0x3fff + 8000))
  {
    z = 0x1p10000L;
    x *= 0x1p-10000L;
    y *= 0x1p-10000L;
  }
  else
    if (ey < (0x3fff - 8000))
  {
    z = 0x1p-10000L;
    x *= 0x1p10000L;
    y *= 0x1p10000L;
  }
  sq(&hx, &lx, x);
  sq(&hy, &ly, y);
  return z * sqrtl(((ly + lx) + hy) + hx);
}

