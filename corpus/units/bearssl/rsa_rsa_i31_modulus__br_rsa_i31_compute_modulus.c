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
void br_i31_decode(uint32_t *x, const void *src, size_t len);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i31_encode(void *dst, size_t len, const uint32_t *x);
void br_i31_mulacc(uint32_t *d, const uint32_t *a, const uint32_t *b);
size_t br_rsa_i31_compute_modulus(void *n, const br_rsa_private_key *sk)
{
  uint32_t tmp[(2 * ((4096 + 30) / 31)) + 5];
  uint32_t *t;
  uint32_t *p;
  uint32_t *q;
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
  if ((31 * tlen) < ((plen << 3) + 31))
  {
    return 0;
  }
  br_i31_decode(t, pbuf, plen);
  p = t;
  plen = (p[0] + 63) >> 5;
  t += plen;
  tlen -= plen;
  if ((31 * tlen) < ((qlen << 3) + 31))
  {
    return 0;
  }
  br_i31_decode(t, qbuf, qlen);
  q = t;
  qlen = (q[0] + 63) >> 5;
  t += qlen;
  tlen -= qlen;
  if (tlen < ((plen + qlen) + 1))
  {
    return 0;
  }
  nlen = (sk->n_bitlen + 7) >> 3;
  if (n != ((void *) 0))
  {
    br_i31_zero(t, p[0]);
    br_i31_mulacc(t, p, q);
    br_i31_encode(n, nlen, t);
  }
  return nlen;
}

