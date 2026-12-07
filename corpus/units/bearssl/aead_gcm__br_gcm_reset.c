typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef void (*br_ghash)(void *y, const void *h, const void *data, size_t len);
typedef struct br_block_ctr_class_ br_block_ctr_class;
struct br_block_ctr_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_ctr_class **ctx, const void *key, size_t key_len);
  uint32_t (*run)(const br_block_ctr_class * const *ctx, const void *iv, uint32_t cc, void *data, size_t len);
};
typedef struct br_aead_class_ br_aead_class;
struct br_aead_class_
{
  size_t tag_size;
  void (*reset)(const br_aead_class **cc, const void *iv, size_t len);
  void (*aad_inject)(const br_aead_class **cc, const void *data, size_t len);
  void (*flip)(const br_aead_class **cc);
  void (*run)(const br_aead_class **cc, int encrypt, void *data, size_t len);
  void (*get_tag)(const br_aead_class **cc, void *tag);
  uint32_t (*check_tag)(const br_aead_class **cc, const void *tag);
  void (*get_tag_trunc)(const br_aead_class **cc, void *tag, size_t len);
  uint32_t (*check_tag_trunc)(const br_aead_class **cc, const void *tag, size_t len);
};
typedef struct 
{
  const br_aead_class *vtable;
  const br_block_ctr_class **bctx;
  br_ghash gh;
  unsigned char h[16];
  unsigned char j0_1[12];
  unsigned char buf[16];
  unsigned char y[16];
  uint32_t j0_2;
  uint32_t jc;
  uint64_t count_aad;
  uint64_t count_ctr;
} br_gcm_context;
inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

void br_gcm_reset(br_gcm_context *ctx, const void *iv, size_t len)
{
  if (len == 12)
  {
    memcpy(ctx->j0_1, iv, 12);
    ctx->j0_2 = 1;
  }
  else
  {
    unsigned char ty[16];
    unsigned char tmp[16];
    memset(ty, 0, sizeof(ty));
    ctx->gh(ty, ctx->h, iv, len);
    memset(tmp, 0, 8);
    br_enc64be(tmp + 8, ((uint64_t) len) << 3);
    ctx->gh(ty, ctx->h, tmp, 16);
    memcpy(ctx->j0_1, ty, 12);
    ctx->j0_2 = br_dec32be(ty + 12);
  }
  ctx->jc = ctx->j0_2 + 1;
  memset(ctx->y, 0, sizeof(ctx->y));
  ctx->count_aad = 0;
  ctx->count_ctr = 0;
}

