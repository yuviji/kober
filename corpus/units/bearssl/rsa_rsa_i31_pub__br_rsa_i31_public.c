typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
void br_i31_decode(uint32_t *x, const void *src, size_t len);
uint32_t br_i31_decode_mod(uint32_t *x, const void *src, size_t len, const uint32_t *m);
void br_i31_encode(void *dst, size_t len, const uint32_t *x);
uint32_t br_i31_ninv31(uint32_t x);
uint32_t br_i31_modpow_opt(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *tmp, size_t twlen);
uint32_t br_rsa_i31_public(unsigned char *x, size_t xlen, const br_rsa_public_key *pk)
{
  const unsigned char *n;
  size_t nlen;
  uint32_t tmp[1 + (4 * (2 + ((4096 + 30) / 31)))];
  uint32_t *m;
  uint32_t *a;
  uint32_t *t;
  size_t fwlen;
  long z;
  uint32_t m0i;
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
    z -= 31;
    fwlen++;
  }

  fwlen += fwlen & 1;
  m = tmp;
  a = m + fwlen;
  t = m + (2 * fwlen);
  br_i31_decode(m, n, nlen);
  m0i = br_i31_ninv31(m[1]);
  r = m0i & 1;
  r &= br_i31_decode_mod(a, x, xlen, m);
  br_i31_modpow_opt(a, pk->e, pk->elen, m, m0i, t, (4 * (2 + ((4096 + 30) / 31))) - (2 * fwlen));
  br_i31_encode(x, xlen, a);
  return r;
}

