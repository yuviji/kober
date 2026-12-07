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
  uint32_t val_md5[4];
  uint32_t val_sha1[5];
} br_md5sha1_context;
inline static void br_enc32le(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) x;
  buf[1] = (unsigned char) (x >> 8);
  buf[2] = (unsigned char) (x >> 16);
  buf[3] = (unsigned char) (x >> 24);
}

inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static void br_enc64le(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32le(buf, (uint32_t) x);
  br_enc32le(buf + 4, (uint32_t) (x >> 32));
}

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

void br_range_enc32le(void *dst, const uint32_t *v, size_t num);
void br_range_enc32be(void *dst, const uint32_t *v, size_t num);
void br_md5_round(const unsigned char *buf, uint32_t *val);
void br_sha1_round(const unsigned char *buf, uint32_t *val);
void br_md5sha1_out(const br_md5sha1_context *cc, void *dst)
{
  unsigned char buf[64];
  uint32_t val_md5[4];
  uint32_t val_sha1[5];
  size_t ptr;
  unsigned char *out;
  uint64_t count;
  count = cc->count;
  ptr = ((size_t) count) & 63;
  memcpy(buf, cc->buf, ptr);
  memcpy(val_md5, cc->val_md5, sizeof(val_md5));
  memcpy(val_sha1, cc->val_sha1, sizeof(val_sha1));
  buf[ptr++] = 0x80;
  if (ptr > 56)
  {
    memset(buf + ptr, 0, 64 - ptr);
    br_md5_round(buf, val_md5);
    br_sha1_round(buf, val_sha1);
    memset(buf, 0, 56);
  }
  else
  {
    memset(buf + ptr, 0, 56 - ptr);
  }
  count <<= 3;
  br_enc64le(buf + 56, count);
  br_md5_round(buf, val_md5);
  br_enc64be(buf + 56, count);
  br_sha1_round(buf, val_sha1);
  out = dst;
  br_range_enc32le(out, val_md5, 4);
  br_range_enc32be(out + 16, val_sha1, 5);
}

