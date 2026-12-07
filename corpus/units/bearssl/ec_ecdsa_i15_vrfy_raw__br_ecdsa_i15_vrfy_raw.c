typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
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
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

uint32_t br_i15_iszero(const uint16_t *x);
uint16_t br_i15_ninv15(uint16_t x);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_modpow(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *t1, uint16_t *t2);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m);
void br_i15_decode(uint16_t *x, const void *src, size_t len);
void br_i15_from_monty(uint16_t *x, const uint16_t *m, uint16_t m0i);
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
void br_ecdsa_i15_bits2int(uint16_t *x, const void *src, size_t len, uint32_t ebitlen);
uint32_t br_ecdsa_i15_vrfy_raw(const br_ec_impl *impl, const void *hash, size_t hash_len, const br_ec_public_key *pk, const void *sig, size_t sig_len)
{
  const br_ec_curve_def *cd;
  uint16_t n[(528 + 29) / 15];
  uint16_t r[(528 + 29) / 15];
  uint16_t s[(528 + 29) / 15];
  uint16_t t1[(528 + 29) / 15];
  uint16_t t2[(528 + 29) / 15];
  unsigned char tx[(528 + 7) >> 3];
  unsigned char ty[(528 + 7) >> 3];
  unsigned char eU[1 + (((528 + 7) >> 3) << 1)];
  size_t nlen;
  size_t rlen;
  size_t ulen;
  uint16_t n0i;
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
  br_i15_decode(n, cd->order, nlen);
  n0i = br_i15_ninv15(n[1]);
  if (!br_i15_decode_mod(r, sig, rlen, n))
  {
    return 0;
  }
  if (!br_i15_decode_mod(s, ((const unsigned char *) sig) + rlen, rlen, n))
  {
    return 0;
  }
  if (br_i15_iszero(s))
  {
    return 0;
  }
  br_i15_from_monty(s, n, n0i);
  memcpy(tx, cd->order, nlen);
  tx[nlen - 1] -= 2;
  br_i15_modpow(s, tx, nlen, n, n0i, t1, t2);
  br_ecdsa_i15_bits2int(t1, hash, hash_len, n[0]);
  br_i15_sub(t1, n, br_i15_sub(t1, n, 0) ^ 1);
  br_i15_montymul(t2, t1, s, n, n0i);
  br_i15_encode(ty, nlen, t2);
  br_i15_montymul(t1, r, s, n, n0i);
  br_i15_encode(tx, nlen, t1);
  ulen = cd->generator_len;
  memcpy(eU, pk->q, ulen);
  res = impl->muladd(eU, (void *) 0, ulen, tx, nlen, ty, nlen, cd->curve);
  br_i15_zero(t1, n[0]);
  br_i15_decode(t1, &eU[1], ulen >> 1);
  t1[0] = n[0];
  br_i15_sub(t1, n, br_i15_sub(t1, n, 0) ^ 1);
  res &= ~br_i15_sub(t1, r, 1);
  res &= br_i15_iszero(t1);
  return res;
}

