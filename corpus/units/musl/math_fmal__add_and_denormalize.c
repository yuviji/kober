typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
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

long double add_and_denormalize(long double a, long double b, int scale)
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

