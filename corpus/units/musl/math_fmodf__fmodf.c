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

typedef unsigned int uint32_t;
float fmodf(float x, float y)
{
  union 
  {
    float f;
    uint32_t i;
  } ux = {x}, uy = {y};
  int ex = (ux.i >> 23) & 0xff;
  int ey = (uy.i >> 23) & 0xff;
  uint32_t sx = ux.i & 0x80000000;
  uint32_t i;
  uint32_t uxi = ux.i;
  if ((((uy.i << 1) == 0) || (((sizeof(y)) == (sizeof(float))) ? ((__FLOAT_BITS(y) & 0x7fffffff) > 0x7f800000) : (((sizeof(y)) == (sizeof(double))) ? ((__DOUBLE_BITS(y) & ((-1ULL) >> 1)) > (0x7ffULL << 52)) : (__fpclassifyl(y) == 0)))) || (ex == 0xff))
    return (x * y) / (x * y);
  if ((uxi << 1) <= (uy.i << 1))
  {
    if ((uxi << 1) == (uy.i << 1))
      return 0 * x;
    return x;
  }
  if (!ex)
  {
    for (i = uxi << 9; (i >> 31) == 0; ex--, i <<= 1)
      ;

    uxi <<= (-ex) + 1;
  }
  else
  {
    uxi &= (-1U) >> 9;
    uxi |= 1U << 23;
  }
  if (!ey)
  {
    for (i = uy.i << 9; (i >> 31) == 0; ey--, i <<= 1)
      ;

    uy.i <<= (-ey) + 1;
  }
  else
  {
    uy.i &= (-1U) >> 9;
    uy.i |= 1U << 23;
  }
  for (; ex > ey; ex--)
  {
    i = uxi - uy.i;
    if ((i >> 31) == 0)
    {
      if (i == 0)
        return 0 * x;
      uxi = i;
    }
    uxi <<= 1;
  }

  i = uxi - uy.i;
  if ((i >> 31) == 0)
  {
    if (i == 0)
      return 0 * x;
    uxi = i;
  }
  for (; (uxi >> 23) == 0; uxi <<= 1, ex--)
    ;

  if (ex > 0)
  {
    uxi -= 1U << 23;
    uxi |= ((uint32_t) ex) << 23;
  }
  else
  {
    uxi >>= (-ex) + 1;
  }
  uxi |= sx;
  ux.i = uxi;
  return ux.f;
}

