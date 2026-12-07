typedef unsigned long size_t;
void *memset(void *, int, size_t);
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

uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_bit_length(uint32_t *x, size_t xlen);
void br_i31_decode(uint32_t *x, const void *src, size_t len);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i31_rshift(uint32_t *x, int count);
uint32_t br_i31_ninv31(uint32_t x);
uint32_t br_i31_moddiv(uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i, uint32_t *t);
uint32_t get_pubexp(const unsigned char *pbuf, size_t plen, const unsigned char *dpbuf, size_t dplen)
{
  uint32_t tmp[6 * ((((4096 + 64) >> 1) + 61) / 31)];
  uint32_t *p;
  uint32_t *dp;
  uint32_t *x;
  size_t len;
  uint32_t e;
  while ((plen > 0) && ((*pbuf) == 0))
  {
    pbuf++;
    plen--;
  }

  if (((plen == 0) || (plen < 5)) || (plen > (((4096 + 64) >> 1) / 8)))
  {
    return 0;
  }
  while ((dplen > 0) && ((*dpbuf) == 0))
  {
    dpbuf++;
    dplen--;
  }

  if (((dplen > plen) || (dplen == 0)) || ((dplen == plen) && (dpbuf[0] > pbuf[0])))
  {
    return 0;
  }
  if (((pbuf[plen - 1] & 3) != 3) || ((dpbuf[dplen - 1] & 1) != 1))
  {
    return 0;
  }
  p = tmp;
  br_i31_decode(p, pbuf, plen);
  len = (p[0] + 63) >> 5;
  br_i31_rshift(p, 1);
  dp = p + len;
  memset(dp, 0, len * (sizeof(*dp)));
  br_i31_decode(dp, dpbuf, dplen);
  dp[0] = p[0];
  br_i31_sub(dp, p, NOT(br_i31_sub(dp, p, 0)));
  if (br_i31_sub(dp, p, 0) == 0)
  {
    return 0;
  }
  x = dp + len;
  br_i31_zero(x, p[0]);
  x[1] = 1;
  if (br_i31_moddiv(x, dp, p, br_i31_ninv31(p[1]), x + len) == 0)
  {
    return 0;
  }
  e = ((uint32_t) x[1]) | (((uint32_t) x[2]) << 31);
  e &= -GT(34, br_i31_bit_length(x + 1, len - 1));
  e &= -(e & 1);
  return e;
}

