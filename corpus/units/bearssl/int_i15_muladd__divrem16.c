typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

uint32_t divrem16(uint32_t x, uint32_t d, uint32_t *r)
{
  int i;
  uint32_t q;
  q = 0;
  d <<= 16;
  for (i = 16; i >= 0; i--)
  {
    uint32_t ctl;
    ctl = NOT(GT(d, x));
    q |= ctl << i;
    x -= (-ctl) & d;
    d >>= 1;
  }

  if (r != ((void *) 0))
  {
    *r = x;
  }
  return q;
}

