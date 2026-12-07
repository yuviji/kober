typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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

uint32_t br_divrem(uint32_t hi, uint32_t lo, uint32_t d, uint32_t *r);
inline static uint32_t br_rem(uint32_t hi, uint32_t lo, uint32_t d)
{
  uint32_t r;
  br_divrem(hi, lo, d, &r);
  return r;
}

inline static uint32_t br_div(uint32_t hi, uint32_t lo, uint32_t d)
{
  uint32_t r;
  return br_divrem(hi, lo, d, &r);
}

inline static uint32_t br_i32_word(const uint32_t *a, uint32_t off)
{
  size_t u;
  unsigned int j;
  u = ((size_t) (off >> 5)) + 1;
  j = ((unsigned int) off) & 31;
  if (j == 0)
  {
    return a[u];
  }
  else
  {
    return (a[u] >> j) | (a[u + 1] << (32 - j));
  }
}

uint32_t br_i32_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i32_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
void br_i32_muladd_small(uint32_t *x, uint32_t z, const uint32_t *m)
{
  uint32_t m_bitlen;
  size_t u;
  size_t mlen;
  uint32_t a0;
  uint32_t a1;
  uint32_t b0;
  uint32_t hi;
  uint32_t g;
  uint32_t q;
  uint32_t tb;
  uint32_t chf;
  uint32_t clow;
  uint32_t under;
  uint32_t over;
  uint64_t cc;
  m_bitlen = m[0];
  if (m_bitlen == 0)
  {
    return;
  }
  if (m_bitlen <= 32)
  {
    x[1] = br_rem(x[1], z, m[1]);
    return;
  }
  mlen = (m_bitlen + 31) >> 5;
  a0 = br_i32_word(x, m_bitlen - 32);
  hi = x[mlen];
  memmove(x + 2, x + 1, (mlen - 1) * (sizeof(*x)));
  x[1] = z;
  a1 = br_i32_word(x, m_bitlen - 32);
  b0 = br_i32_word(m, m_bitlen - 32);
  g = br_div(a0, a1, b0);
  q = MUX(EQ(a0, b0), 0xFFFFFFFF, MUX(EQ(g, 0), 0, g - 1));
  cc = 0;
  tb = 1;
  for (u = 1; u <= mlen; u++)
  {
    uint32_t mw;
    uint32_t zw;
    uint32_t xw;
    uint32_t nxw;
    uint64_t zl;
    mw = m[u];
    zl = (((uint64_t) mw) * ((uint64_t) q)) + cc;
    cc = (uint32_t) (zl >> 32);
    zw = (uint32_t) zl;
    xw = x[u];
    nxw = xw - zw;
    cc += (uint64_t) GT(nxw, xw);
    x[u] = nxw;
    tb = MUX(EQ(nxw, mw), tb, GT(nxw, mw));
  }

  chf = (uint32_t) (cc >> 32);
  clow = (uint32_t) cc;
  over = chf | GT(clow, hi);
  under = (~over) & (tb | ((~chf) & GT(hi, clow)));
  br_i32_add(x, m, over);
  br_i32_sub(x, m, under);
}

