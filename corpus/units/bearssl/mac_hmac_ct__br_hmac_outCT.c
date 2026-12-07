typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
  br_hash_compat_context dig;
  unsigned char kso[64];
  size_t out_len;
} br_hmac_context;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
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

void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
inline static size_t hash_size(const br_hash_class *dig)
{
  return ((unsigned int) (dig->desc >> 8)) & 0x7F;
}

inline static size_t block_size(const br_hash_class *dig)
{
  unsigned int ls;
  ls = ((unsigned int) (dig->desc >> 23)) & 0x0F;
  return ((size_t) 1) << ls;
}

size_t br_hmac_outCT(const br_hmac_context *ctx, const void *data, size_t len, size_t min_len, size_t max_len, void *out)
{
  const br_hash_class *dig;
  br_hash_compat_context hc;
  int be;
  uint32_t po;
  uint32_t bs;
  uint32_t kr;
  uint32_t km;
  uint32_t kl;
  uint32_t kz;
  uint32_t u;
  uint64_t count;
  uint64_t ncount;
  uint64_t bit_len;
  unsigned char tmp1[64];
  unsigned char tmp2[64];
  size_t hlen;
  hc = ctx->dig;
  dig = hc.vtable;
  be = (dig->desc & (((uint32_t) 1) << 30)) != 0;
  po = 9;
  if (dig->desc & (((uint32_t) 1) << 29))
  {
    po += 8;
  }
  bs = block_size(dig);
  hlen = hash_size(dig);
  count = dig->state(&hc.vtable, tmp1);
  bit_len = (count + ((uint64_t) len)) << 3;
  ncount = (count + ((uint64_t) min_len)) & (~((uint64_t) (bs - 1)));
  if (ncount > count)
  {
    size_t zlen;
    zlen = (size_t) (ncount - count);
    dig->update(&hc.vtable, data, zlen);
    data = ((const unsigned char *) data) + zlen;
    len -= zlen;
    max_len -= zlen;
    count = ncount;
  }
  kr = ((uint32_t) count) & (bs - 1);
  kz = ((((((kr + ((uint32_t) len)) + po) + bs) - 1) & (~(bs - 1))) - 1) - kr;
  kl = kz - 7;
  km = (((((kr + ((uint32_t) max_len)) + po) + bs) - 1) & (~(bs - 1))) - kr;
  memset(tmp2, 0, sizeof(tmp2));
  for (u = 0; u < km; u++)
  {
    uint32_t v;
    uint32_t d;
    uint32_t e;
    uint32_t x0;
    uint32_t x1;
    unsigned char x[1];
    d = (u < max_len) ? (((const unsigned char *) data)[u]) : (0x00);
    v = (kr + u) & (bs - 1);
    if (v >= (bs - 8))
    {
      unsigned int j;
      j = (v - (bs - 8)) << 3;
      if (be)
      {
        e = (uint32_t) (bit_len >> (56 - j));
      }
      else
      {
        e = (uint32_t) (bit_len >> j);
      }
      e &= 0xFF;
    }
    else
    {
      e = 0x00;
    }
    x0 = MUX(EQ(u, (uint32_t) len), 0x80, d);
    x1 = MUX(GT(kl, u), 0x00, e);
    x[0] = MUX(NOT(GT(u, (uint32_t) len)), x0, x1);
    dig->update(&hc.vtable, x, 1);
    if (v == (bs - 1))
    {
      dig->state(&hc.vtable, tmp1);
      br_ccopy(EQ(u, kz), tmp2, tmp1, hlen);
    }
  }

  dig->init(&hc.vtable);
  dig->set_state(&hc.vtable, ctx->kso, (uint64_t) bs);
  dig->update(&hc.vtable, tmp2, hlen);
  dig->out(&hc.vtable, tmp2);
  memcpy(out, tmp2, ctx->out_len);
  return ctx->out_len;
}

