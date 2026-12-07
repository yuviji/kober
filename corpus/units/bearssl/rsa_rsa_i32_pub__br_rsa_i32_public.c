typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct 
{
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
void br_i32_decode(uint32_t *x, const void *src, size_t len);
uint32_t br_i32_decode_mod(uint32_t *x, const void *src, size_t len, const uint32_t *m);
void br_i32_encode(void *dst, size_t len, const uint32_t *x);
uint32_t br_i32_ninv32(uint32_t x);
void br_i32_modpow(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *t1, uint32_t *t2);
uint32_t br_rsa_i32_public(unsigned char *x, size_t xlen, const br_rsa_public_key *pk)
{
  const unsigned char *n;
  size_t nlen;
  uint32_t m[1 + (4096 >> 5)];
  uint32_t a[1 + (4096 >> 5)];
  uint32_t t1[1 + (4096 >> 5)];
  uint32_t t2[1 + (4096 >> 5)];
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
  br_i32_decode(m, n, nlen);
  m0i = br_i32_ninv32(m[1]);
  r = m0i & 1;
  r &= br_i32_decode_mod(a, x, xlen, m);
  br_i32_modpow(a, pk->e, pk->elen, m, m0i, t1, t2);
  br_i32_encode(x, xlen, a);
  return r;
}

