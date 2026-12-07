typedef unsigned long size_t;
typedef unsigned short uint16_t;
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

inline static uint32_t NEQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return (q | (-q)) >> 31;
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

inline static uint32_t BIT_LENGTH(uint32_t x)
{
  uint32_t k;
  uint32_t c;
  k = NEQ(x, 0);
  c = GT(x, 0xFFFF);
  x = MUX(c, x >> 16, x);
  k += c << 4;
  c = GT(x, 0x00FF);
  x = MUX(c, x >> 8, x);
  k += c << 3;
  c = GT(x, 0x000F);
  x = MUX(c, x >> 4, x);
  k += c << 2;
  c = GT(x, 0x0003);
  x = MUX(c, x >> 2, x);
  k += c << 1;
  k += GT(x, 0x0001);
  return k;
}

uint32_t br_i15_bit_length(uint16_t *x, size_t xlen)
{
  uint32_t tw;
  uint32_t twk;
  tw = 0;
  twk = 0;
  while ((xlen--) > 0)
  {
    uint32_t w;
    uint32_t c;
    c = EQ(tw, 0);
    w = x[xlen];
    tw = MUX(c, w, tw);
    twk = MUX(c, (uint32_t) xlen, twk);
  }

  return (twk << 4) + BIT_LENGTH(tw);
}

