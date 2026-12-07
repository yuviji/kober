typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef struct 
{
  int curve;
  unsigned char *q;
  size_t qlen;
} br_ec_public_key;
typedef struct 
{
  uint32_t supported_curves;
  const unsigned char *(*generator)(int curve, size_t *len);
  const unsigned char *(*order)(int curve, size_t *len);
  size_t (*xoff)(int curve, size_t *len);
  uint32_t (*mul)(unsigned char *G, size_t Glen, const unsigned char *x, size_t xlen, int curve);
  size_t (*mulgen)(unsigned char *R, const unsigned char *x, size_t xlen, int curve);
  uint32_t (*muladd)(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve);
} br_ec_impl;
uint32_t br_i31_iszero(const uint32_t *x);
uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
void br_i31_decode(uint32_t *x, const void *src, size_t len);
uint32_t br_i31_decode_mod(uint32_t *x, const void *src, size_t len, const uint32_t *m);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i31_encode(void *dst, size_t len, const uint32_t *x);
uint32_t br_i31_ninv31(uint32_t x);
void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
void br_i31_from_monty(uint32_t *x, const uint32_t *m, uint32_t m0i);
void br_i31_modpow(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *t1, uint32_t *t2);
typedef struct 
{
  int curve;
  const unsigned char *order;
  size_t order_len;
  const unsigned char *generator;
  size_t generator_len;
} br_ec_curve_def;
extern const br_ec_curve_def br_secp256r1;
extern const br_ec_curve_def br_secp384r1;
extern const br_ec_curve_def br_secp521r1;
void br_ecdsa_i31_bits2int(uint32_t *x, const void *src, size_t len, uint32_t ebitlen);
uint32_t br_ecdsa_i31_vrfy_raw(const br_ec_impl *impl, const void *hash, size_t hash_len, const br_ec_public_key *pk, const void *sig, size_t sig_len)
{
  const br_ec_curve_def *cd;
  uint32_t n[(528 + 61) / 31];
  uint32_t r[(528 + 61) / 31];
  uint32_t s[(528 + 61) / 31];
  uint32_t t1[(528 + 61) / 31];
  uint32_t t2[(528 + 61) / 31];
  unsigned char tx[(528 + 7) >> 3];
  unsigned char ty[(528 + 7) >> 3];
  unsigned char eU[1 + (((528 + 7) >> 3) << 1)];
  size_t nlen;
  size_t rlen;
  size_t ulen;
  uint32_t n0i;
  uint32_t res;
  if (((impl->supported_curves >> pk->curve) & 1) == 0)
  {
    return 0;
  }
  switch (pk->curve)
  {
    case 23:
      cd = &br_secp256r1;
      break;

    case 24:
      cd = &br_secp384r1;
      break;

    case 25:
      cd = &br_secp521r1;
      break;

    default:
      return 0;

  }

  if (sig_len & 1)
  {
    return 0;
  }
  rlen = sig_len >> 1;
  if (pk->qlen != cd->generator_len)
  {
    return 0;
  }
  nlen = cd->order_len;
  br_i31_decode(n, cd->order, nlen);
  n0i = br_i31_ninv31(n[1]);
  if (!br_i31_decode_mod(r, sig, rlen, n))
  {
    return 0;
  }
  if (!br_i31_decode_mod(s, ((const unsigned char *) sig) + rlen, rlen, n))
  {
    return 0;
  }
  if (br_i31_iszero(s))
  {
    return 0;
  }
  br_i31_from_monty(s, n, n0i);
  memcpy(tx, cd->order, nlen);
  tx[nlen - 1] -= 2;
  br_i31_modpow(s, tx, nlen, n, n0i, t1, t2);
  br_ecdsa_i31_bits2int(t1, hash, hash_len, n[0]);
  br_i31_sub(t1, n, br_i31_sub(t1, n, 0) ^ 1);
  br_i31_montymul(t2, t1, s, n, n0i);
  br_i31_encode(ty, nlen, t2);
  br_i31_montymul(t1, r, s, n, n0i);
  br_i31_encode(tx, nlen, t1);
  ulen = cd->generator_len;
  memcpy(eU, pk->q, ulen);
  res = impl->muladd(eU, (void *) 0, ulen, tx, nlen, ty, nlen, cd->curve);
  br_i31_zero(t1, n[0]);
  br_i31_decode(t1, &eU[1], ulen >> 1);
  t1[0] = n[0];
  br_i31_sub(t1, n, br_i31_sub(t1, n, 0) ^ 1);
  res &= ~br_i31_sub(t1, r, 1);
  res &= br_i31_iszero(t1);
  return res;
}

