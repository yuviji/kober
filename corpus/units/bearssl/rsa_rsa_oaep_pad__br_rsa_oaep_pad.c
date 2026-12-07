typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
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
  unsigned char *n;
  size_t nlen;
  unsigned char *e;
  size_t elen;
} br_rsa_public_key;
inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

void br_mgf1_xor(void *data, size_t len, const br_hash_class *dig, const void *seed, size_t seed_len);
static void hash_data(const br_hash_class *dig, void *dst, const void *src, size_t len)
{
  br_hash_compat_context hc;
  hc.vtable = dig;
  dig->init(&hc.vtable);
  dig->update(&hc.vtable, src, len);
  dig->out(&hc.vtable, dst);
}

size_t br_rsa_oaep_pad(const br_prng_class **rnd, const br_hash_class *dig, const void *label, size_t label_len, const br_rsa_public_key *pk, void *dst, size_t dst_max_len, const void *src, size_t src_len)
{
  size_t k;
  size_t hlen;
  unsigned char *buf;
  hlen = br_digest_size(dig);
  k = pk->nlen;
  while ((k > 0) && (pk->n[k - 1] == 0))
  {
    k--;
  }

  if (((k < ((hlen << 1) + 2)) || (src_len > ((k - (hlen << 1)) - 2))) || (dst_max_len < k))
  {
    return 0;
  }
  buf = dst;
  memmove((buf + k) - src_len, src, src_len);
  hash_data(dig, (buf + 1) + hlen, label, label_len);
  memset((buf + 1) + (hlen << 1), 0, ((k - src_len) - (hlen << 1)) - 2);
  buf[(k - src_len) - 1] = 0x01;
  (*rnd)->generate(rnd, buf + 1, hlen);
  br_mgf1_xor((buf + 1) + hlen, (k - hlen) - 1, dig, buf + 1, hlen);
  br_mgf1_xor(buf + 1, hlen, dig, (buf + 1) + hlen, (k - hlen) - 1);
  buf[0] = 0x00;
  return k;
}

