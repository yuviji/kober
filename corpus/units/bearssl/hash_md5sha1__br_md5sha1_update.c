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
  uint32_t val_md5[4];
  uint32_t val_sha1[5];
} br_md5sha1_context;
void br_md5_round(const unsigned char *buf, uint32_t *val);
void br_sha1_round(const unsigned char *buf, uint32_t *val);
void br_md5sha1_update(br_md5sha1_context *cc, const void *data, size_t len)
{
  const unsigned char *buf;
  size_t ptr;
  buf = data;
  ptr = ((size_t) cc->count) & 63;
  while (len > 0)
  {
    size_t clen;
    clen = 64 - ptr;
    if (clen > len)
    {
      clen = len;
    }
    memcpy(cc->buf + ptr, buf, clen);
    ptr += clen;
    buf += clen;
    len -= clen;
    cc->count += (uint64_t) clen;
    if (ptr == 64)
    {
      br_md5_round(cc->buf, cc->val_md5);
      br_sha1_round(cc->buf, cc->val_sha1);
      ptr = 0;
    }
  }

}

