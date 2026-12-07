typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
typedef unsigned long uintptr_t;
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
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

uint16_t br_i15_ninv15(uint16_t x);
uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_to_monty(uint16_t *x, const uint16_t *m);
uint32_t br_i15_modpow_opt(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *tmp, size_t twlen);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
void br_i15_decode_reduce(uint16_t *x, const void *src, size_t len, const uint16_t *m);
void br_i15_reduce(uint16_t *x, const uint16_t *a, const uint16_t *m);
void br_i15_mulacc(uint16_t *d, const uint16_t *a, const uint16_t *b);
uint32_t br_rsa_i15_private(unsigned char *x, const br_rsa_private_key *sk)
{
  const unsigned char *p;
  const unsigned char *q;
  size_t plen;
  size_t qlen;
  size_t fwlen;
  uint16_t p0i;
  uint16_t q0i;
  size_t xlen;
  size_t u;
  uint16_t tmp[1 + (8 * (2 + ((((4096 + 64) >> 1) + 14) / 15)))];
  long z;
  uint16_t *mp;
  uint16_t *mq;
  uint16_t *s1;
  uint16_t *s2;
  uint16_t *t1;
  uint16_t *t2;
  uint16_t *t3;
  uint32_t r;
  p = sk->p;
  plen = sk->plen;
  while ((plen > 0) && ((*p) == 0))
  {
    p++;
    plen--;
  }

  q = sk->q;
  qlen = sk->qlen;
  while ((qlen > 0) && ((*q) == 0))
  {
    q++;
    qlen--;
  }

  z = ((long) ((plen > qlen) ? (plen) : (qlen))) << 3;
  fwlen = 1;
  while (z > 0)
  {
    z -= 15;
    fwlen++;
  }

  fwlen += fwlen & 1;
  if ((6 * fwlen) > (8 * (2 + ((((4096 + 64) >> 1) + 14) / 15))))
  {
    return 0;
  }
  xlen = (sk->n_bitlen + 7) >> 3;
  mq = tmp;
  if ((((uintptr_t) mq) & 2) == 0)
  {
    mq++;
  }
  br_i15_decode(mq, q, qlen);
  t1 = mq + fwlen;
  br_i15_decode(t1, p, plen);
  t2 = mq + (2 * fwlen);
  br_i15_zero(t2, mq[0]);
  br_i15_mulacc(t2, mq, t1);
  t3 = mq + (4 * fwlen);
  br_i15_encode(t3, xlen, t2);
  u = xlen;
  r = 0;
  while (u > 0)
  {
    uint32_t wn;
    uint32_t wx;
    u--;
    wn = ((unsigned char *) t3)[u];
    wx = x[u];
    r = ((wx - (wn + r)) >> 8) & 1;
  }

  mp = mq + (2 * fwlen);
  memmove(mp, t1, fwlen * (sizeof(*t1)));
  q0i = br_i15_ninv15(mq[1]);
  s2 = mq + fwlen;
  br_i15_decode_reduce(s2, x, xlen, mq);
  r &= br_i15_modpow_opt(s2, sk->dq, sk->dqlen, mq, q0i, mq + (3 * fwlen), (8 * (2 + ((((4096 + 64) >> 1) + 14) / 15))) - (3 * fwlen));
  p0i = br_i15_ninv15(mp[1]);
  s1 = mq + (3 * fwlen);
  br_i15_decode_reduce(s1, x, xlen, mp);
  r &= br_i15_modpow_opt(s1, sk->dp, sk->dplen, mp, p0i, mq + (4 * fwlen), (8 * (2 + ((((4096 + 64) >> 1) + 14) / 15))) - (4 * fwlen));
  t1 = mq + (4 * fwlen);
  t2 = mq + (5 * fwlen);
  br_i15_reduce(t2, s2, mp);
  br_i15_add(s1, mp, br_i15_sub(s1, t2, 1));
  br_i15_to_monty(s1, mp);
  br_i15_decode_reduce(t1, sk->iq, sk->iqlen, mp);
  br_i15_montymul(t2, s1, t1, mp, p0i);
  t3 = s2;
  br_i15_mulacc(t3, mq, t2);
  br_i15_encode(x, xlen, t3);
  return (p0i & q0i) & r;
}

