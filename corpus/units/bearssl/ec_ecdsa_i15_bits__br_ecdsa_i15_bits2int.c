typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

void br_i15_rshift(uint16_t *x, int count);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
void br_ecdsa_i15_bits2int(uint16_t *x, const void *src, size_t len, uint32_t ebitlen)
{
  uint32_t bitlen;
  uint32_t hbitlen;
  int sc;
  bitlen = ebitlen - (ebitlen >> 4);
  hbitlen = ((uint32_t) len) << 3;
  if (hbitlen > bitlen)
  {
    len = (bitlen + 7) >> 3;
    sc = (int) ((hbitlen - bitlen) & 7);
  }
  else
  {
    sc = 0;
  }
  br_i15_zero(x, ebitlen);
  br_i15_decode(x, src, len);
  br_i15_rshift(x, sc);
  x[0] = ebitlen;
}

