typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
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
size_t br_ccm_get_tag(br_ccm_context *ctx, void *tag)
{
  size_t ptr;
  size_t u;
  ptr = ctx->ptr;
  if (ptr != 0)
  {
    memset(ctx->buf + ptr, 0, (sizeof(ctx->buf)) - ptr);
    (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, ctx->buf, sizeof(ctx->buf));
  }
  for (u = 0; u < ctx->tag_len; u++)
  {
    ctx->cbcmac[u] ^= ctx->tagmask[u];
  }

  memcpy(tag, ctx->cbcmac, ctx->tag_len);
  return ctx->tag_len;
}

