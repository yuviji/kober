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

long double copysignl(long double, long double);
long double frexpl(long double, int *);
int ilogbl(long double);
long double nextafterl(long double, long double);
long double scalbnl(long double, int);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
int feclearexcept(int);
int feraiseexcept(int);
int fetestexcept(int);
int fegetround(void);
int fesetround(int);
struct dd
{
  long double hi;
  long double lo;
};
inline static struct dd dd_add(long double a, long double b)
{
  struct dd ret;
  long double s;
  ret.hi = a + b;
  s = ret.hi - a;
  ret.lo = (a - (ret.hi - s)) + (b - s);
  return ret;
}

inline static long double add_adjusted(long double a, long double b)
{
  struct dd sum;
  union ldshape u;
  sum = dd_add(a, b);
  if (sum.lo != 0)
  {
    u.f = sum.hi;
    if (!(u.i.m & 1))
      sum.hi = nextafterl(sum.hi, __builtin_inff() * sum.lo);
  }
  return sum.hi;
}

inline static long double add_and_denormalize(long double a, long double b, int scale)
{
  struct dd sum;
  int bits_lost;
  union ldshape u;
  sum = dd_add(a, b);
  if (sum.lo != 0)
  {
    u.f = sum.hi;
    bits_lost = ((-u.i.se) - scale) + 1;
    if ((bits_lost != 1) ^ (u.i.m & 1))
      sum.hi = nextafterl(sum.hi, __builtin_inff() * sum.lo);
  }
  return scalbnl(sum.hi, scale);
}

inline static struct dd dd_mul(long double a, long double b)
{
  struct dd ret;
  long double ha;
  long double hb;
  long double la;
  long double lb;
  long double p;
  long double q;
  p = a * (0x1p32L + 1);
  ha = a - p;
  ha += p;
  la = a - ha;
  p = b * (0x1p32L + 1);
  hb = b - p;
  hb += p;
  lb = b - hb;
  p = ha * hb;
  q = (ha * lb) + (la * hb);
  ret.hi = p + q;
  ret.lo = ((p - ret.hi) + q) + (la * lb);
  return ret;
}

long double fmal(long double x, long double y, long double z)
{
  #pragma STDC FENV_ACCESS ON
  long double xs;
  long double ys;
  long double zs;
  long double adj;
  struct dd xy;
  struct dd r;
  int oround;
  int ex;
  int ey;
  int ez;
  int spread;
  if ((!(((sizeof(x)) == (sizeof(float))) ? ((__FLOAT_BITS(x) & 0x7fffffff) < 0x7f800000) : (((sizeof(x)) == (sizeof(double))) ? ((__DOUBLE_BITS(x) & ((-1ULL) >> 1)) < (0x7ffULL << 52)) : (__fpclassifyl(x) > 1)))) || (!(((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) < 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) < (0x7ffULL << 52)) : (__fpclassifyl(y) > 1)))))
    return (x * y) + z;
  if (!(((sizeof(z)) == (sizeof(float))) ? ((__FLOAT_BITS(z) & 0x7fffffff) < 0x7f800000) : (((sizeof(z)) == (sizeof(double))) ? ((__DOUBLE_BITS(z) & ((-1ULL) >> 1)) < (0x7ffULL << 52)) : (__fpclassifyl(z) > 1))))
    return z;
  if ((x == 0.0) || (y == 0.0))
    return (x * y) + z;
  if (z == 0.0)
    return x * y;
  xs = frexpl(x, &ex);
  ys = frexpl(y, &ey);
  zs = frexpl(z, &ez);
  oround = fegetround();
  spread = (ex + ey) - ez;
  if (spread < (-64))
  {
    feraiseexcept(32);
    if (!(((sizeof(z)) == (sizeof(float))) ? (((__FLOAT_BITS(z) + 0x00800000) & 0x7fffffff) >= 0x01000000) : (((sizeof(z)) == (sizeof(double))) ? (((__DOUBLE_BITS(z) + (1ULL << 52)) & ((-1ULL) >> 1)) >= (1ULL << 53)) : (__fpclassifyl(z) == 4))))
      feraiseexcept(16);
    switch (oround)
    {
      default:
        return z;

      case 0xc00:
        if (((x > 0.0) ^ (y < 0.0)) ^ (z < 0.0))
        return z;
      else
        return nextafterl(z, 0);

      case 0x400:
        if ((x > 0.0) ^ (y < 0.0))
        return z;
      else
        return nextafterl(z, -__builtin_inff());

      case 0x800:
        if ((x > 0.0) ^ (y < 0.0))
        return nextafterl(z, __builtin_inff());
      else
        return z;

    }

  }
  if (spread <= (64 * 2))
    zs = scalbnl(zs, -spread);
  else
    zs = copysignl(3.3621031431120935063e-4932L, zs);
  fesetround(0);
  xy = dd_mul(xs, ys);
  r = dd_add(xy.hi, zs);
  spread = ex + ey;
  if (r.hi == 0.0)
  {
    fesetround(oround);
    volatile long double vzs = zs;
    return (xy.hi + vzs) + scalbnl(xy.lo, spread);
  }
  if (oround != 0)
  {
    long double ret;
    int e = fetestexcept(32);
    feclearexcept(32);
    fesetround(oround);
    adj = r.lo + xy.lo;
    ret = scalbnl(r.hi + adj, spread);
    if ((ilogbl(ret) < (-16382)) && fetestexcept(32))
      feraiseexcept(16);
    else
      if (e)
      feraiseexcept(32);
    return ret;
  }
  adj = add_adjusted(r.lo, xy.lo);
  if ((spread + ilogbl(r.hi)) > (-16383))
    return scalbnl(r.hi + adj, spread);
  else
    return add_and_denormalize(r.hi, adj, spread);
}

