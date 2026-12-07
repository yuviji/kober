typedef unsigned long size_t;
typedef unsigned long uintptr_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
uint16_t br_i15_ninv15(uint16_t x);
uint32_t br_i15_modpow_opt(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *tmp, size_t twlen);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
uint32_t br_rsa_i15_public(unsigned char *x, size_t xlen, const br_rsa_public_key *pk)
{
  const unsigned char *n;
  size_t nlen;
  uint16_t tmp[1 + (4 * (2 + ((4096 + 14) / 15)))];
  uint16_t *m;
  uint16_t *a;
  uint16_t *t;
  size_t fwlen;
  long z;
  uint16_t m0i;
  uint32_t r;
  n = pk->n;
  nlen = pk->nlen;
  while ((nlen > 0) && ((*n) == 0))
  {
    n++;
    nlen--;
  }

  if (((nlen == 0) || (nlen > (4096 >> 3))) || (xlen != nlen))
  {
    return 0;
  }
  z = ((long) nlen) << 3;
  fwlen = 1;
  while (z > 0)
  {
    z -= 15;
    fwlen++;
  }

  fwlen += fwlen & 1;
  m = tmp;
  if ((((uintptr_t) m) & 2) == 0)
  {
    m++;
  }
  a = m + fwlen;
  t = m + (2 * fwlen);
  br_i15_decode(m, n, nlen);
  m0i = br_i15_ninv15(m[1]);
  r = m0i & 1;
  r &= br_i15_decode_mod(a, x, xlen, m);
  br_i15_modpow_opt(a, pk->e, pk->elen, m, m0i, t, (4 * (2 + ((4096 + 14) / 15))) - (2 * fwlen));
  br_i15_encode(x, xlen, a);
  return r;
}

