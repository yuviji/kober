typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef struct 
{
  uint32_t n_bitlen;
  unsigned char *p;
  size_t plen;
  unsigned char *q;
  size_t qlen;
  unsigned char *dp;
  size_t dplen;
  unsigned char *dq;
  size_t dqlen;
  unsigned char *iq;
  size_t iqlen;
} br_rsa_private_key;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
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

inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

uint16_t br_i15_ninv15(uint16_t x);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_rshift(uint16_t *x, int count);
uint32_t br_i15_bit_length(uint16_t *x, size_t xlen);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
uint32_t br_i15_moddiv(uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i, uint16_t *t);
static uint32_t get_pubexp(const unsigned char *pbuf, size_t plen, const unsigned char *dpbuf, size_t dplen)
{
  uint16_t tmp[6 * ((((4096 + 64) >> 1) + 29) / 15)];
  uint16_t *p;
  uint16_t *dp;
  uint16_t *x;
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
  br_i15_decode(p, pbuf, plen);
  len = (p[0] + 31) >> 4;
  br_i15_rshift(p, 1);
  dp = p + len;
  memset(dp, 0, len * (sizeof(*dp)));
  br_i15_decode(dp, dpbuf, dplen);
  dp[0] = p[0];
  br_i15_sub(dp, p, NOT(br_i15_sub(dp, p, 0)));
  if (br_i15_sub(dp, p, 0) == 0)
  {
    return 0;
  }
  x = dp + len;
  br_i15_zero(x, p[0]);
  x[1] = 1;
  if (br_i15_moddiv(x, dp, p, br_i15_ninv15(p[1]), x + len) == 0)
  {
    return 0;
  }
  e = (((uint32_t) x[1]) | (((uint32_t) x[2]) << 15)) | (((uint32_t) x[3]) << 30);
  e &= -GT(35, br_i15_bit_length(x + 1, len - 1));
  e &= -(e & 1);
  return e;
}

uint32_t br_rsa_i15_compute_pubexp(const br_rsa_private_key *sk)
{
  uint32_t ep;
  uint32_t eq;
  ep = get_pubexp(sk->p, sk->plen, sk->dp, sk->dplen);
  eq = get_pubexp(sk->q, sk->qlen, sk->dq, sk->dqlen);
  return ep & (-EQ(ep, eq));
}

