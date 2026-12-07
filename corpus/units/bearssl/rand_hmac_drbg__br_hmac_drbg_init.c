typedef unsigned long size_t;
void *memset(void *, int, size_t);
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
extern const br_prng_class br_hmac_drbg_vtable;
void br_hmac_drbg_generate(br_hmac_drbg_context *ctx, void *out, size_t len);
void br_hmac_drbg_update(br_hmac_drbg_context *ctx, const void *seed, size_t seed_len);
inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

void br_hmac_drbg_init(br_hmac_drbg_context *ctx, const br_hash_class *digest_class, const void *seed, size_t len)
{
  size_t hlen;
  ctx->vtable = &br_hmac_drbg_vtable;
  hlen = br_digest_size(digest_class);
  memset(ctx->K, 0x00, hlen);
  memset(ctx->V, 0x01, hlen);
  ctx->digest_class = digest_class;
  br_hmac_drbg_update(ctx, seed, len);
}

const br_prng_class br_hmac_drbg_vtable = {sizeof(br_hmac_drbg_context), (void (*)(const br_prng_class **, const void *, const void *, size_t)) (&br_hmac_drbg_init), (void (*)(const br_prng_class **, void *, size_t)) (&br_hmac_drbg_generate), (void (*)(const br_prng_class **, const void *, size_t)) (&br_hmac_drbg_update)};
