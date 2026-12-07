typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

uint32_t br_divrem(uint32_t hi, uint32_t lo, uint32_t d, uint32_t *r)
{
  uint32_t q;
  uint32_t ch;
  uint32_t cf;
  int k;
  q = 0;
  ch = EQ(hi, d);
  hi = MUX(ch, 0, hi);
  for (k = 31; k > 0; k--)
  {
    int j;
    uint32_t w;
    uint32_t ctl;
    uint32_t hi2;
    uint32_t lo2;
    j = 32 - k;
    w = (hi << j) | (lo >> k);
    ctl = NOT(GT(d, w)) | (hi >> k);
    hi2 = (w - d) >> j;
    lo2 = lo - (d << k);
    hi = MUX(ctl, hi2, hi);
    lo = MUX(ctl, lo2, lo);
    q |= ctl << k;
  }

  cf = NOT(GT(d, lo)) | hi;
  q |= cf;
  *r = MUX(cf, lo - d, lo);
  return q;
}

