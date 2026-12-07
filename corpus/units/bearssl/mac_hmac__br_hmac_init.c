typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
typedef struct 
{
  br_hash_compat_context dig;
  unsigned char kso[64];
  size_t out_len;
} br_hmac_context;
inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

inline static size_t block_size(const br_hash_class *dig)
{
  unsigned int ls;
  ls = ((unsigned int) (dig->desc >> 23)) & 0x0F;
  return ((size_t) 1) << ls;
}

void br_hmac_init(br_hmac_context *ctx, const br_hmac_key_context *kc, size_t out_len)
{
  const br_hash_class *dig;
  size_t blen;
  size_t hlen;
  dig = kc->dig_vtable;
  blen = block_size(dig);
  dig->init(&ctx->dig.vtable);
  dig->set_state(&ctx->dig.vtable, kc->ksi, (uint64_t) blen);
  memcpy(ctx->kso, kc->kso, sizeof(kc->kso));
  hlen = br_digest_size(dig);
  if ((out_len > 0) && (out_len < hlen))
  {
    hlen = out_len;
  }
  ctx->out_len = hlen;
}

