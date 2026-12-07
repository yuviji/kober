typedef unsigned long size_t;
void *memmove(void *, const void *, size_t);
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
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

inline static size_t br_digest_size(const br_hash_class *digest_class)
{
  return ((size_t) (digest_class->desc >> 8)) & 0x7F;
}

void br_mgf1_xor(void *data, size_t len, const br_hash_class *dig, const void *seed, size_t seed_len);
static void xor_hash_data(const br_hash_class *dig, void *dst, const void *src, size_t len)
{
  br_hash_compat_context hc;
  unsigned char tmp[64];
  unsigned char *buf;
  size_t u;
  size_t hlen;
  hc.vtable = dig;
  dig->init(&hc.vtable);
  dig->update(&hc.vtable, src, len);
  dig->out(&hc.vtable, tmp);
  buf = dst;
  hlen = br_digest_size(dig);
  for (u = 0; u < hlen; u++)
  {
    buf[u] ^= tmp[u];
  }

}

uint32_t br_rsa_oaep_unpad(const br_hash_class *dig, const void *label, size_t label_len, void *data, size_t *len)
{
  size_t u;
  size_t k;
  size_t hlen;
  unsigned char *buf;
  uint32_t r;
  uint32_t s;
  uint32_t zlen;
  hlen = br_digest_size(dig);
  k = *len;
  buf = data;
  if (k < ((hlen << 1) + 2))
  {
    return 0;
  }
  br_mgf1_xor(buf + 1, hlen, dig, (buf + 1) + hlen, (k - hlen) - 1);
  br_mgf1_xor((buf + 1) + hlen, (k - hlen) - 1, dig, buf + 1, hlen);
  xor_hash_data(dig, (buf + 1) + hlen, label, label_len);
  r = 1 - ((buf[0] + 0xFF) >> 8);
  s = 0;
  zlen = 0;
  for (u = hlen + 1; u < k; u++)
  {
    uint32_t w;
    uint32_t nz;
    w = buf[u];
    nz = r & ((w + 0xFF) >> 8);
    s |= nz & EQ(w, 0x01);
    r &= NOT(nz);
    zlen += r;
  }

  s &= NOT(GT((uint32_t) hlen, zlen));
  if (s)
  {
    size_t plen;
    plen = (2 + hlen) + zlen;
    k -= plen;
    memmove(buf, buf + plen, k);
    *len = k;
  }
  return s;
}

