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
extern const br_hash_class br_md5_vtable;
extern const br_hash_class br_sha1_vtable;
typedef struct 
{
  const void *data;
  size_t len;
} br_tls_prf_seed_chunk;
void br_tls_phash(void *dst, size_t len, const br_hash_class *dig, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed);
void br_tls10_prf(void *dst, size_t len, const void *secret, size_t secret_len, const char *label, size_t seed_num, const br_tls_prf_seed_chunk *seed)
{
  const unsigned char *s1;
  size_t slen;
  s1 = secret;
  slen = (secret_len + 1) >> 1;
  memset(dst, 0, len);
  br_tls_phash(dst, len, &br_md5_vtable, s1, slen, label, seed_num, seed);
  br_tls_phash(dst, len, &br_sha1_vtable, (s1 + secret_len) - slen, slen, label, seed_num, seed);
}

