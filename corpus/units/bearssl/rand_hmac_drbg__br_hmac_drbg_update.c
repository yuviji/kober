typedef unsigned long size_t;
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
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[4];
} br_md5_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[5];
} br_sha1_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val[8];
} br_sha224_context;
typedef br_sha224_context br_sha256_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[128];
  uint64_t count;
  uint64_t val[8];
} br_sha384_context;
typedef br_sha384_context br_sha512_context;
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[64];
  uint64_t count;
  uint32_t val_md5[4];
  uint32_t val_sha1[5];
} br_md5sha1_context;
typedef union 
{
  const br_hash_class *vtable;
  br_md5_context md5;
  br_sha1_context sha1;
  br_sha224_context sha224;
  br_sha256_context sha256;
  br_sha384_context sha384;
  br_sha512_context sha512;
  br_md5sha1_context md5sha1;
} br_hash_compat_context;
typedef struct 
{
  const br_hash_class *dig_vtable;
  unsigned char ksi[64];
  unsigned char kso[64];
} br_hmac_key_context;
void br_hmac_key_init(br_hmac_key_context *kc, const br_hash_class *digest_vtable, const void *key, size_t key_len);
typedef struct 
{
  br_hash_compat_context dig;
  unsigned char kso[64];
  size_t out_len;
} br_hmac_context;
void br_hmac_init(br_hmac_context *ctx, const br_hmac_key_context *kc, size_t out_len);
void br_hmac_update(br_hmac_context *ctx, const void *data, size_t len);
size_t br_hmac_out(const br_hmac_context *ctx, void *out);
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
inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

void br_hmac_drbg_update(br_hmac_drbg_context *ctx, const void *seed, size_t len)
{
  const br_hash_class *dig;
  br_hmac_key_context kc;
  br_hmac_context hc;
  size_t hlen;
  unsigned char x;
  dig = ctx->digest_class;
  hlen = br_digest_size(dig);
  br_hmac_key_init(&kc, dig, ctx->K, hlen);
  br_hmac_init(&hc, &kc, 0);
  br_hmac_update(&hc, ctx->V, hlen);
  x = 0x00;
  br_hmac_update(&hc, &x, 1);
  br_hmac_update(&hc, seed, len);
  br_hmac_out(&hc, ctx->K);
  br_hmac_key_init(&kc, dig, ctx->K, hlen);
  br_hmac_init(&hc, &kc, 0);
  br_hmac_update(&hc, ctx->V, hlen);
  br_hmac_out(&hc, ctx->V);
  if (len == 0)
  {
    return;
  }
  br_hmac_init(&hc, &kc, 0);
  br_hmac_update(&hc, ctx->V, hlen);
  x = 0x01;
  br_hmac_update(&hc, &x, 1);
  br_hmac_update(&hc, seed, len);
  br_hmac_out(&hc, ctx->K);
  br_hmac_key_init(&kc, dig, ctx->K, hlen);
  br_hmac_init(&hc, &kc, 0);
  br_hmac_update(&hc, ctx->V, hlen);
  br_hmac_out(&hc, ctx->V);
}

