typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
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

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

uint32_t br_divrem(uint32_t hi, uint32_t lo, uint32_t d, uint32_t *r);
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

void br_i15_encode(void *dst, size_t len, const uint16_t *x);
uint32_t br_i15_bit_length(uint16_t *x, size_t xlen);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
void br_i15_mulacc(uint16_t *d, const uint16_t *a, const uint16_t *b);
size_t br_rsa_i15_compute_privexp(void *d, const br_rsa_private_key *sk, uint32_t e)
{
  uint16_t tmp[(4 * ((((4096 + 64) >> 1) + 14) / 15)) + 12];
  uint16_t *p;
  uint16_t *q;
  uint16_t *k;
  uint16_t *m;
  uint16_t *z;
  uint16_t *phi;
  const unsigned char *pbuf;
  const unsigned char *qbuf;
  size_t plen;
  size_t qlen;
  size_t u;
  size_t len;
  size_t dlen;
  uint32_t r;
  uint32_t a;
  uint32_t b;
  uint32_t u0;
  uint32_t v0;
  uint32_t u1;
  uint32_t v1;
  uint32_t he;
  uint32_t hr;
  int i;
  if ((e < 3) || ((e & 1) == 0))
  {
    return 0;
  }
  pbuf = sk->p;
  plen = sk->plen;
  while ((plen > 0) && ((*pbuf) == 0))
  {
    pbuf++;
    plen--;
  }

  if (((plen < 5) || (plen > (((4096 + 64) >> 1) / 8))) || ((pbuf[plen - 1] & 1) != 1))
  {
    return 0;
  }
  qbuf = sk->q;
  qlen = sk->qlen;
  while ((qlen > 0) && ((*qbuf) == 0))
  {
    qbuf++;
    qlen--;
  }

  if (((qlen < 5) || (qlen > (((4096 + 64) >> 1) / 8))) || ((qbuf[qlen - 1] & 1) != 1))
  {
    return 0;
  }
  dlen = (sk->n_bitlen + 7) >> 3;
  if (d == ((void *) 0))
  {
    return dlen;
  }
  p = tmp;
  br_i15_decode(p, pbuf, plen);
  plen = (p[0] + 15) >> 4;
  q = (p + 1) + plen;
  br_i15_decode(q, qbuf, qlen);
  qlen = (q[0] + 15) >> 4;
  p[1]--;
  q[1]--;
  phi = (q + 1) + qlen;
  br_i15_zero(phi, p[0]);
  br_i15_mulacc(phi, p, q);
  len = (phi[0] + 15) >> 4;
  memmove(tmp, phi, (1 + len) * (sizeof(*phi)));
  phi = tmp;
  phi[0] = br_i15_bit_length(phi + 1, len);
  len = (phi[0] + 15) >> 4;
  r = 0;
  for (u = len; u >= 1; u--)
  {
    uint32_t hi;
    uint32_t lo;
    hi = r >> 17;
    lo = (r << 15) + phi[u];
    phi[u] = br_divrem(hi, lo, e, &r);
  }

  if (r == 0)
  {
    return 0;
  }
  k = phi;
  a = e;
  b = r;
  u0 = 1;
  v0 = 0;
  u1 = r;
  v1 = e - 1;
  hr = (r + 1) >> 1;
  he = (e >> 1) + 1;
  for (i = 0; i < 62; i++)
  {
    uint32_t oa;
    uint32_t ob;
    uint32_t agtb;
    uint32_t bgta;
    uint32_t sab;
    uint32_t sba;
    uint32_t da;
    uint32_t db;
    uint32_t ctl;
    oa = a & 1;
    ob = b & 1;
    agtb = GT(a, b);
    bgta = GT(b, a);
    sab = (oa & ob) & agtb;
    sba = (oa & ob) & bgta;
    ctl = GT(v1, v0);
    a -= b & (-sab);
    u0 -= (u1 - (r & (-ctl))) & (-sab);
    v0 -= (v1 - (e & (-ctl))) & (-sab);
    ctl = GT(v0, v1);
    b -= a & (-sba);
    u1 -= (u0 - (r & (-ctl))) & (-sba);
    v1 -= (v0 - (e & (-ctl))) & (-sba);
    da = NOT(oa) | sab;
    db = (oa & NOT(ob)) | sba;
    ctl = v0 & 1;
    a ^= (a ^ (a >> 1)) & (-da);
    u0 ^= (u0 ^ ((u0 >> 1) + (hr & (-ctl)))) & (-da);
    v0 ^= (v0 ^ ((v0 >> 1) + (he & (-ctl)))) & (-da);
    ctl = v1 & 1;
    b ^= (b ^ (b >> 1)) & (-db);
    u1 ^= (u1 ^ ((u1 >> 1) + (hr & (-ctl)))) & (-db);
    v1 ^= (v1 ^ ((v1 >> 1) + (he & (-ctl)))) & (-db);
  }

  if (a != 1)
  {
    return 0;
  }
  m = (k + 1) + len;
  m[0] = (2 << 4) + 2;
  m[1] = v0 & 0x7FFF;
  m[2] = (v0 >> 15) & 0x7FFF;
  m[3] = v0 >> 30;
  z = m + 4;
  br_i15_zero(z, k[0]);
  z[1] = u0 & 0x7FFF;
  z[2] = (u0 >> 15) & 0x7FFF;
  z[3] = u0 >> 30;
  br_i15_mulacc(z, k, m);
  br_i15_encode(d, dlen, z);
  return dlen;
}

