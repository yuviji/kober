typedef unsigned long size_t;
void *memset(void *, int, size_t);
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
void br_i32_decode(uint32_t *x, const void *src, size_t len);
void br_i32_reduce(uint32_t *x, const uint32_t *a, const uint32_t *m);
void br_i32_decode_reduce(uint32_t *x, const void *src, size_t len, const uint32_t *m);
void br_i32_encode(void *dst, size_t len, const uint32_t *x);
uint32_t br_i32_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i32_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
void br_i32_mulacc(uint32_t *d, const uint32_t *a, const uint32_t *b);
inline static void br_i32_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

uint32_t br_i32_ninv32(uint32_t x);
void br_i32_to_monty(uint32_t *x, const uint32_t *m);
void br_i32_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
void br_i32_modpow(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *t1, uint32_t *t2);
uint32_t br_rsa_i32_private(unsigned char *x, const br_rsa_private_key *sk)
{
  const unsigned char *p;
  const unsigned char *q;
  size_t plen;
  size_t qlen;
  uint32_t tmp[6 * (1 + (((4096 + 64) >> 1) >> 5))];
  uint32_t *mp;
  uint32_t *mq;
  uint32_t *s1;
  uint32_t *s2;
  uint32_t *t1;
  uint32_t *t2;
  uint32_t *t3;
  uint32_t p0i;
  uint32_t q0i;
  size_t xlen;
  size_t u;
  uint32_t r;
  mq = tmp;
  mp = tmp + (1 + (((4096 + 64) >> 1) >> 5));
  t2 = tmp + (2 * (1 + (((4096 + 64) >> 1) >> 5)));
  s2 = tmp + (3 * (1 + (((4096 + 64) >> 1) >> 5)));
  s1 = tmp + (4 * (1 + (((4096 + 64) >> 1) >> 5)));
  t1 = tmp + (5 * (1 + (((4096 + 64) >> 1) >> 5)));
  t3 = s2;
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

  if ((plen > (((4096 + 64) >> 1) >> 3)) || (qlen > (((4096 + 64) >> 1) >> 3)))
  {
    return 0;
  }
  br_i32_decode(mp, p, plen);
  br_i32_decode(mq, q, qlen);
  br_i32_zero(t2, mp[0]);
  br_i32_mulacc(t2, mp, mq);
  xlen = (sk->n_bitlen + 7) >> 3;
  br_i32_encode(t2 + (2 * (1 + (((4096 + 64) >> 1) >> 5))), xlen, t2);
  u = xlen;
  r = 0;
  while (u > 0)
  {
    uint32_t wn;
    uint32_t wx;
    u--;
    wn = ((unsigned char *) (t2 + (2 * (1 + (((4096 + 64) >> 1) >> 5)))))[u];
    wx = x[u];
    r = ((wx - (wn + r)) >> 8) & 1;
  }

  p0i = br_i32_ninv32(mp[1]);
  br_i32_decode_reduce(s1, x, xlen, mp);
  br_i32_modpow(s1, sk->dp, sk->dplen, mp, p0i, t1, t2);
  q0i = br_i32_ninv32(mq[1]);
  br_i32_decode_reduce(s2, x, xlen, mq);
  br_i32_modpow(s2, sk->dq, sk->dqlen, mq, q0i, t1, t2);
  br_i32_reduce(t2, s2, mp);
  br_i32_add(s1, mp, br_i32_sub(s1, t2, 1));
  br_i32_to_monty(s1, mp);
  br_i32_decode_reduce(t1, sk->iq, sk->iqlen, mp);
  br_i32_montymul(t2, s1, t1, mp, p0i);
  br_i32_mulacc(t3, mq, t2);
  br_i32_encode(x, xlen, t3);
  return (p0i & q0i) & r;
}

