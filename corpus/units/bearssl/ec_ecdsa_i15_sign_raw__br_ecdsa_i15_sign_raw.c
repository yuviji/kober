typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct br_hash_class_ br_hash_class;
struct br_hash_class_
{
  size_t context_size;
  uint32_t desc;
  void (*init)(const br_hash_class **ctx);
  void (*update)(const br_hash_class **ctx, const void *data, size_t len);
  void (*out)(const br_hash_class * const *ctx, void *dst);
  uint64_t (*state)(const br_hash_class * const *ctx, void *dst);
  void (*set_state)(const br_hash_class **ctx, const void *stb, uint64_t count);
};
typedef struct br_prng_class_ br_prng_class;
struct br_prng_class_
{
  size_t context_size;
  void (*init)(const br_prng_class **ctx, const void *params, const void *seed, size_t seed_len);
  void (*generate)(const br_prng_class **ctx, void *out, size_t len);
  void (*update)(const br_prng_class **ctx, const void *seed, size_t seed_len);
};
typedef struct 
{
  const br_prng_class *vtable;
  unsigned char K[64];
  unsigned char V[64];
  const br_hash_class *digest_class;
} br_hmac_drbg_context;
void br_hmac_drbg_init(br_hmac_drbg_context *ctx, const br_hash_class *digest_class, const void *seed, size_t seed_len);
void br_hmac_drbg_generate(br_hmac_drbg_context *ctx, void *out, size_t len);
typedef struct 
{
  int curve;
  unsigned char *x;
  size_t xlen;
} br_ec_private_key;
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
uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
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
size_t br_ecdsa_i15_sign_raw(const br_ec_impl *impl, const br_hash_class *hf, const void *hash_value, const br_ec_private_key *sk, void *sig)
{
  const br_ec_curve_def *cd;
  uint16_t n[(528 + 29) / 15];
  uint16_t r[(528 + 29) / 15];
  uint16_t s[(528 + 29) / 15];
  uint16_t x[(528 + 29) / 15];
  uint16_t m[(528 + 29) / 15];
  uint16_t k[(528 + 29) / 15];
  uint16_t t1[(528 + 29) / 15];
  uint16_t t2[(528 + 29) / 15];
  unsigned char tt[((528 + 7) >> 3) << 1];
  unsigned char eU[1 + (((528 + 7) >> 3) << 1)];
  size_t hash_len;
  size_t nlen;
  size_t ulen;
  uint16_t n0i;
  uint32_t ctl;
  br_hmac_drbg_context drbg;
  if (((impl->supported_curves >> sk->curve) & 1) == 0)
  {
    return 0;
  }
  switch (sk->curve)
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

  nlen = cd->order_len;
  br_i15_decode(n, cd->order, nlen);
  n0i = br_i15_ninv15(n[1]);
  if (!br_i15_decode_mod(x, sk->x, sk->xlen, n))
  {
    return 0;
  }
  if (br_i15_iszero(x))
  {
    return 0;
  }
  hash_len = (hf->desc >> 8) & 0x7F;
  br_ecdsa_i15_bits2int(m, hash_value, hash_len, n[0]);
  br_i15_sub(m, n, br_i15_sub(m, n, 0) ^ 1);
  br_i15_encode(tt, nlen, x);
  br_i15_encode(tt + nlen, nlen, m);
  br_hmac_drbg_init(&drbg, hf, tt, nlen << 1);
  for (;;)
  {
    br_hmac_drbg_generate(&drbg, tt, nlen);
    br_ecdsa_i15_bits2int(k, tt, nlen, n[0]);
    if (br_i15_iszero(k))
    {
      continue;
    }
    if (br_i15_sub(k, n, 0))
    {
      break;
    }
  }

  br_i15_encode(tt, nlen, k);
  ulen = impl->mulgen(eU, tt, nlen, sk->curve);
  br_i15_zero(r, n[0]);
  br_i15_decode(r, &eU[1], ulen >> 1);
  r[0] = n[0];
  br_i15_sub(r, n, br_i15_sub(r, n, 0) ^ 1);
  br_i15_from_monty(k, n, n0i);
  br_i15_from_monty(k, n, n0i);
  memcpy(tt, cd->order, nlen);
  tt[nlen - 1] -= 2;
  br_i15_modpow(k, tt, nlen, n, n0i, t1, t2);
  br_i15_from_monty(m, n, n0i);
  br_i15_montymul(t1, x, r, n, n0i);
  ctl = br_i15_add(t1, m, 1);
  ctl |= br_i15_sub(t1, n, 0) ^ 1;
  br_i15_sub(t1, n, ctl);
  br_i15_montymul(s, t1, k, n, n0i);
  br_i15_encode(sig, nlen, r);
  br_i15_encode(((unsigned char *) sig) + nlen, nlen, s);
  return nlen << 1;
}

