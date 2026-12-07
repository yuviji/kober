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
  unsigned char buf[128];
  uint64_t count;
  uint32_t val_32[25];
  uint64_t val_64[16];
  const br_hash_class *impl[6];
} br_multihash_context;
typedef union 
{
  const br_hash_class *vtable;
  br_md5_context md5;
  br_sha1_context sha1;
  br_sha224_context sha224;
  br_sha256_context sha256;
  br_sha384_context sha384;
  br_sha512_context sha512;
} gen_hash_context;
static size_t get_state_offset(int id)
{
  if (id >= 5)
  {
    return __builtin_offsetof(br_multihash_context, val_64) + (((size_t) (id - 5)) * (8 * (sizeof(uint64_t))));
  }
  else
  {
    unsigned int x;
    x = id - 1;
    x = ((x + (x & (x >> 1))) << 2) + (x >> 1);
    return __builtin_offsetof(br_multihash_context, val_32) + (x * (sizeof(uint32_t)));
  }
}

void br_multihash_update(br_multihash_context *ctx, const void *data, size_t len)
{
  const unsigned char *buf;
  size_t ptr;
  buf = data;
  ptr = ((size_t) ctx->count) & 127;
  while (len > 0)
  {
    size_t clen;
    clen = 128 - ptr;
    if (clen > len)
    {
      clen = len;
    }
    memcpy(ctx->buf + ptr, buf, clen);
    ptr += clen;
    buf += clen;
    len -= clen;
    ctx->count += (uint64_t) clen;
    if (ptr == 128)
    {
      int i;
      for (i = 1; i <= 6; i++)
      {
        const br_hash_class *hc;
        hc = ctx->impl[i - 1];
        if (hc != ((void *) 0))
        {
          gen_hash_context g;
          unsigned char *state;
          state = ((unsigned char *) ctx) + get_state_offset(i);
          hc->set_state(&g.vtable, state, ctx->count - 128);
          hc->update(&g.vtable, ctx->buf, 128);
          hc->state(&g.vtable, state);
        }
      }

      ptr = 0;
    }
  }

}

