typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct br_block_ctrcbc_class_ br_block_ctrcbc_class;
struct br_block_ctrcbc_class_
{
  size_t context_size;
  unsigned int block_size;
  unsigned int log_block_size;
  void (*init)(const br_block_ctrcbc_class **ctx, const void *key, size_t key_len);
  void (*encrypt)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *cbcmac, void *data, size_t len);
  void (*decrypt)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *cbcmac, void *data, size_t len);
  void (*ctr)(const br_block_ctrcbc_class * const *ctx, void *ctr, void *data, size_t len);
  void (*mac)(const br_block_ctrcbc_class * const *ctx, void *cbcmac, const void *data, size_t len);
};
typedef struct 
{
  const br_block_ctrcbc_class **bctx;
  unsigned char ctr[16];
  unsigned char cbcmac[16];
  unsigned char tagmask[16];
  unsigned char buf[16];
  size_t ptr;
  size_t tag_len;
} br_ccm_context;
inline static void br_enc16be(void *dst, unsigned int x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 8);
  buf[1] = (unsigned char) x;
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

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

int br_ccm_reset(br_ccm_context *ctx, const void *nonce, size_t nonce_len, uint64_t aad_len, uint64_t data_len, size_t tag_len)
{
  unsigned char tmp[16];
  unsigned int u;
  unsigned int q;
  if ((nonce_len < 7) || (nonce_len > 13))
  {
    return 0;
  }
  if (((tag_len < 4) || (tag_len > 16)) || ((tag_len & 1) != 0))
  {
    return 0;
  }
  q = 15 - ((unsigned int) nonce_len);
  ctx->tag_len = tag_len;
  tmp[0] = (((aad_len > 0) ? (0x40) : (0x00)) | ((((unsigned int) tag_len) - 2) << 2)) | (q - 1);
  memcpy(tmp + 1, nonce, nonce_len);
  for (u = 0; u < q; u++)
  {
    tmp[15 - u] = (unsigned char) data_len;
    data_len >>= 8;
  }

  if (data_len != 0)
  {
    return 0;
  }
  memset(ctx->cbcmac, 0, sizeof(ctx->cbcmac));
  (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, tmp, sizeof(tmp));
  if ((aad_len >> 32) != 0)
  {
    ctx->buf[0] = 0xFF;
    ctx->buf[1] = 0xFF;
    br_enc64be(ctx->buf + 2, aad_len);
    ctx->ptr = 10;
  }
  else
    if (aad_len >= 0xFF00)
  {
    ctx->buf[0] = 0xFF;
    ctx->buf[1] = 0xFE;
    br_enc32be(ctx->buf + 2, (uint32_t) aad_len);
    ctx->ptr = 6;
  }
  else
    if (aad_len > 0)
  {
    br_enc16be(ctx->buf, (unsigned int) aad_len);
    ctx->ptr = 2;
  }
  else
  {
    ctx->ptr = 0;
  }
  ctx->ctr[0] = q - 1;
  memcpy(ctx->ctr + 1, nonce, nonce_len);
  memset((ctx->ctr + 1) + nonce_len, 0, q);
  memset(ctx->tagmask, 0, sizeof(ctx->tagmask));
  (*ctx->bctx)->ctr(ctx->bctx, ctx->ctr, ctx->tagmask, sizeof(ctx->tagmask));
  return 1;
}

