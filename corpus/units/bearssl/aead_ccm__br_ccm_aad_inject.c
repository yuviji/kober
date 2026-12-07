typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
void br_ccm_aad_inject(br_ccm_context *ctx, const void *data, size_t len)
{
  const unsigned char *dbuf;
  size_t ptr;
  dbuf = data;
  ptr = ctx->ptr;
  if (ptr != 0)
  {
    size_t clen;
    clen = (sizeof(ctx->buf)) - ptr;
    if (clen > len)
    {
      memcpy(ctx->buf + ptr, dbuf, len);
      ctx->ptr = ptr + len;
      return;
    }
    memcpy(ctx->buf + ptr, dbuf, clen);
    dbuf += clen;
    len -= clen;
    (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, ctx->buf, sizeof(ctx->buf));
  }
  ptr = len & 15;
  len -= ptr;
  (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, dbuf, len);
  dbuf += len;
  memcpy(ctx->buf, dbuf, ptr);
  ctx->ptr = ptr;
}

