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
void br_hmac_init(br_hmac_context *ctx, const br_hmac_key_context *kc, size_t out_len);
void br_hmac_update(br_hmac_context *ctx, const void *data, size_t len);
size_t br_hmac_out(const br_hmac_context *ctx, void *out);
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
size_t br_hkdf_produce(br_hkdf_context *hc, const void *info, size_t info_len, void *out, size_t out_len)
{
  size_t tlen;
  tlen = 0;
  while (out_len > 0)
  {
    size_t clen;
    if (hc->ptr == hc->dig_len)
    {
      br_hmac_context hmac_ctx;
      unsigned char x;
      hc->chunk_num++;
      if (hc->chunk_num == 256)
      {
        return tlen;
      }
      x = hc->chunk_num;
      br_hmac_init(&hmac_ctx, &hc->u.prk_ctx, 0);
      if (x != 1)
      {
        br_hmac_update(&hmac_ctx, hc->buf, hc->dig_len);
      }
      br_hmac_update(&hmac_ctx, info, info_len);
      br_hmac_update(&hmac_ctx, &x, 1);
      br_hmac_out(&hmac_ctx, hc->buf);
      hc->ptr = 0;
    }
    clen = hc->dig_len - hc->ptr;
    if (clen > out_len)
    {
      clen = out_len;
    }
    memcpy(out, hc->buf + hc->ptr, clen);
    out = ((unsigned char *) out) + clen;
    out_len -= clen;
    hc->ptr += clen;
    tlen += clen;
  }

  return tlen;
}

