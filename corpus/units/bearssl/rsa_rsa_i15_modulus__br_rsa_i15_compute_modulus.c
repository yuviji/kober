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
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

void br_i15_encode(void *dst, size_t len, const uint16_t *x);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
void br_i15_mulacc(uint16_t *d, const uint16_t *a, const uint16_t *b);
size_t br_rsa_i15_compute_modulus(void *n, const br_rsa_private_key *sk)
{
  uint16_t tmp[(2 * ((4096 + 14) / 15)) + 5];
  uint16_t *t;
  uint16_t *p;
  uint16_t *q;
  const unsigned char *pbuf;
  const unsigned char *qbuf;
  size_t nlen;
  size_t plen;
  size_t qlen;
  size_t tlen;
  pbuf = sk->p;
  plen = sk->plen;
  while ((plen > 0) && ((*pbuf) == 0))
  {
    pbuf++;
    plen--;
  }

  qbuf = sk->q;
  qlen = sk->qlen;
  while ((qlen > 0) && ((*qbuf) == 0))
  {
    qbuf++;
    qlen--;
  }

  t = tmp;
  tlen = (sizeof(tmp)) / (sizeof(tmp[0]));
  if ((15 * tlen) < ((plen << 3) + 15))
  {
    return 0;
  }
  br_i15_decode(t, pbuf, plen);
  p = t;
  plen = (p[0] + 31) >> 4;
  t += plen;
  tlen -= plen;
  if ((15 * tlen) < ((qlen << 3) + 15))
  {
    return 0;
  }
  br_i15_decode(t, qbuf, qlen);
  q = t;
  qlen = (q[0] + 31) >> 4;
  t += qlen;
  tlen -= qlen;
  if (tlen < ((plen + qlen) + 1))
  {
    return 0;
  }
  nlen = (sk->n_bitlen + 7) >> 3;
  if (n != ((void *) 0))
  {
    br_i15_zero(t, p[0]);
    br_i15_mulacc(t, p, q);
    br_i15_encode(n, nlen, t);
  }
  return nlen;
}

