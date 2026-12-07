struct dd
{
  long double hi;
  long double lo;
};
struct dd dd_mul(long double a, long double b)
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

