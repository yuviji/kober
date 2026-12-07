typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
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

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
static uint32_t divrem16(uint32_t x, uint32_t d, uint32_t *r)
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

void br_i15_muladd_small(uint16_t *x, uint16_t z, const uint16_t *m)
{
  unsigned int m_bitlen;
  unsigned int mblr;
  size_t u;
  size_t mlen;
  uint32_t hi;
  uint32_t a0;
  uint32_t a;
  uint32_t b;
  uint32_t q;
  uint32_t cc;
  uint32_t tb;
  uint32_t over;
  uint32_t under;
  m_bitlen = m[0];
  if (m_bitlen == 0)
  {
    return;
  }
  if (m_bitlen <= 15)
  {
    uint32_t rem;
    divrem16((((uint32_t) x[1]) << 15) | z, m[1], &rem);
    x[1] = rem;
    return;
  }
  mlen = (m_bitlen + 15) >> 4;
  mblr = m_bitlen & 15;
  hi = x[mlen];
  if (mblr == 0)
  {
    a0 = x[mlen];
    memmove(x + 2, x + 1, (mlen - 1) * (sizeof(*x)));
    x[1] = z;
    a = (a0 << 15) + x[mlen];
    b = m[mlen];
  }
  else
  {
    a0 = (x[mlen] << (15 - mblr)) | (x[mlen - 1] >> mblr);
    memmove(x + 2, x + 1, (mlen - 1) * (sizeof(*x)));
    x[1] = z;
    a = (a0 << 15) | (((x[mlen] << (15 - mblr)) | (x[mlen - 1] >> mblr)) & 0x7FFF);
    b = (m[mlen] << (15 - mblr)) | (m[mlen - 1] >> mblr);
  }
  q = divrem16(a, b, (void *) 0);
  q = MUX(EQ(b, a0), 0x7FFF, (q - 1) + ((q - 1) >> 31));
  cc = 0;
  tb = 1;
  for (u = 1; u <= mlen; u++)
  {
    uint32_t mw;
    uint32_t zl;
    uint32_t xw;
    uint32_t nxw;
    mw = m[u];
    zl = (((uint32_t) mw) * ((uint32_t) q)) + cc;
    cc = zl >> 15;
    zl &= 0x7FFF;
    xw = x[u];
    nxw = xw - zl;
    cc += nxw >> 31;
    nxw &= 0x7FFF;
    x[u] = nxw;
    tb = MUX(EQ(nxw, mw), tb, GT(nxw, mw));
  }

  over = GT(cc, hi);
  under = (~over) & (tb | GT(hi, cc));
  br_i15_add(x, m, over);
  br_i15_sub(x, m, under);
}

