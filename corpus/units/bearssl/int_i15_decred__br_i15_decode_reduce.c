typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

void br_i15_muladd_small(uint16_t *x, uint16_t z, const uint16_t *m);
void br_i15_rshift(uint16_t *x, int count);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
void br_i15_decode_reduce(uint16_t *x, const void *src, size_t len, const uint16_t *m)
{
  uint32_t m_ebitlen;
  uint32_t m_rbitlen;
  size_t mblen;
  size_t k;
  const unsigned char *buf;
  uint32_t acc;
  int acc_len;
  m_ebitlen = m[0];
  if (m_ebitlen == 0)
  {
    x[0] = 0;
    return;
  }
  br_i15_zero(x, m_ebitlen);
  m_rbitlen = m_ebitlen >> 4;
  m_rbitlen = ((m_ebitlen & 15) + (m_rbitlen << 4)) - m_rbitlen;
  mblen = (m_rbitlen + 7) >> 3;
  k = mblen - 1;
  if (k >= len)
  {
    br_i15_decode(x, src, len);
    x[0] = m_ebitlen;
    return;
  }
  buf = src;
  br_i15_decode(x, buf, k);
  x[0] = m_ebitlen;
  acc = 0;
  acc_len = 0;
  while (k < len)
  {
    uint32_t v;
    v = buf[k++];
    acc = (acc << 8) | v;
    acc_len += 8;
    if (acc_len >= 15)
    {
      br_i15_muladd_small(x, acc >> (acc_len - 15), m);
      acc_len -= 15;
      acc &= ~(((uint32_t) (-1)) << acc_len);
    }
  }

  if (acc_len != 0)
  {
    acc = (acc | (x[1] << acc_len)) & 0x7FFF;
    br_i15_rshift(x, 15 - acc_len);
    br_i15_muladd_small(x, acc, m);
  }
}

