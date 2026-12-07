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
inline static size_t br_hmac_size(br_hmac_context *ctx)
{
  return ctx->out_len;
}

typedef struct 
{
  union 
  {
    br_hmac_context hmac_ctx;
    br_hmac_key_context prk_ctx;
  } u;
  unsigned char buf[64];
  size_t ptr;
  size_t dig_len;
  unsigned int chunk_num;
} br_hkdf_context;
extern const unsigned char br_hkdf_no_salt;
inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

const unsigned char br_hkdf_no_salt = 0;
void br_hkdf_init(br_hkdf_context *hc, const br_hash_class *digest_vtable, const void *salt, size_t salt_len)
{
  br_hmac_key_context kc;
  unsigned char tmp[64];
  if (salt == (&br_hkdf_no_salt))
  {
    salt = tmp;
    salt_len = br_digest_size(digest_vtable);
    memset(tmp, 0, salt_len);
  }
  br_hmac_key_init(&kc, digest_vtable, salt, salt_len);
  br_hmac_init(&hc->u.hmac_ctx, &kc, 0);
  hc->dig_len = br_hmac_size(&hc->u.hmac_ctx);
}

