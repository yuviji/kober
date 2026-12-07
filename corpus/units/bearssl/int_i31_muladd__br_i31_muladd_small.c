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

uint32_t br_i31_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
void br_i31_muladd_small(uint32_t *x, uint32_t z, const uint32_t *m)
{
  uint32_t m_bitlen;
  unsigned int mblr;
  size_t u;
  size_t mlen;
  uint32_t a0;
  uint32_t a1;
  uint32_t b0;
  uint32_t hi;
  uint32_t g;
  uint32_t q;
  uint32_t tb;
  uint32_t under;
  uint32_t over;
  uint32_t cc;
  m_bitlen = m[0];
  if (m_bitlen == 0)
  {
    return;
  }
  if (m_bitlen <= 31)
  {
    uint32_t lo;
    hi = x[1] >> 1;
    lo = (x[1] << 31) | z;
    x[1] = br_rem(hi, lo, m[1]);
    return;
  }
  mlen = (m_bitlen + 31) >> 5;
  mblr = ((unsigned int) m_bitlen) & 31;
  hi = x[mlen];
  if (mblr == 0)
  {
    a0 = x[mlen];
    memmove(x + 2, x + 1, (mlen - 1) * (sizeof(*x)));
    x[1] = z;
    a1 = x[mlen];
    b0 = m[mlen];
  }
  else
  {
    a0 = ((x[mlen] << (31 - mblr)) | (x[mlen - 1] >> mblr)) & 0x7FFFFFFF;
    memmove(x + 2, x + 1, (mlen - 1) * (sizeof(*x)));
    x[1] = z;
    a1 = ((x[mlen] << (31 - mblr)) | (x[mlen - 1] >> mblr)) & 0x7FFFFFFF;
    b0 = ((m[mlen] << (31 - mblr)) | (m[mlen - 1] >> mblr)) & 0x7FFFFFFF;
  }
  g = br_div(a0 >> 1, a1 | (a0 << 31), b0);
  q = MUX(EQ(a0, b0), 0x7FFFFFFF, MUX(EQ(g, 0), 0, g - 1));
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
    cc = (uint32_t) (zl >> 31);
    zw = ((uint32_t) zl) & ((uint32_t) 0x7FFFFFFF);
    xw = x[u];
    nxw = xw - zw;
    cc += nxw >> 31;
    nxw &= 0x7FFFFFFF;
    x[u] = nxw;
    tb = MUX(EQ(nxw, mw), tb, GT(nxw, mw));
  }

  over = GT(cc, hi);
  under = (~over) & (tb | GT(hi, cc));
  br_i31_add(x, m, over);
  br_i31_sub(x, m, under);
}

