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
typedef struct 
{
  const void *data;
  size_t len;
} br_tls_prf_seed_chunk;
inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

void br_tls_phash(void *dst, size_t len, const br_hash_class *dig, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed)
{
  unsigned char *buf;
  unsigned char tmp[64];
  unsigned char a[64];
  br_hmac_key_context kc;
  br_hmac_context hc;
  size_t label_len;
  size_t hlen;
  size_t u;
  if (len == 0)
  {
    return;
  }
  buf = dst;
  for (label_len = 0; label[label_len]; label_len++)
    ;

  hlen = br_digest_size(dig);
  br_hmac_key_init(&kc, dig, secret, secret_len);
  br_hmac_init(&hc, &kc, 0);
  br_hmac_update(&hc, label, label_len);
  for (u = 0; u < seed_num; u++)
  {
    br_hmac_update(&hc, seed[u].data, seed[u].len);
  }

  br_hmac_out(&hc, a);
  for (;;)
  {
    br_hmac_init(&hc, &kc, 0);
    br_hmac_update(&hc, a, hlen);
    br_hmac_update(&hc, label, label_len);
    for (u = 0; u < seed_num; u++)
    {
      br_hmac_update(&hc, seed[u].data, seed[u].len);
    }

    br_hmac_out(&hc, tmp);
    for (u = 0; (u < hlen) && (u < len); u++)
    {
      buf[u] ^= tmp[u];
    }

    buf += u;
    len -= u;
    if (len == 0)
    {
      return;
    }
    br_hmac_init(&hc, &kc, 0);
    br_hmac_update(&hc, a, hlen);
    br_hmac_out(&hc, a);
  }

}

