typedef unsigned long size_t;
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
void br_ccm_run(br_ccm_context *ctx, int encrypt, void *data, size_t len)
{
  unsigned char *dbuf;
  size_t ptr;
  dbuf = data;
  ptr = ctx->ptr;
  if (ptr != 0)
  {
    size_t clen;
    size_t u;
    clen = (sizeof(ctx->buf)) - ptr;
    if (clen > len)
    {
      clen = len;
    }
    if (encrypt)
    {
      for (u = 0; u < clen; u++)
      {
        unsigned int w;
        unsigned int x;
        w = ctx->buf[ptr + u];
        x = dbuf[u];
        ctx->buf[ptr + u] = x;
        dbuf[u] = w ^ x;
      }

    }
    else
    {
      for (u = 0; u < clen; u++)
      {
        unsigned int w;
        w = ctx->buf[ptr + u] ^ dbuf[u];
        dbuf[u] = w;
        ctx->buf[ptr + u] = w;
      }

    }
    dbuf += clen;
    len -= clen;
    ptr += clen;
    if (ptr < (sizeof(ctx->buf)))
    {
      ctx->ptr = ptr;
      return;
    }
    (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, ctx->buf, sizeof(ctx->buf));
  }
  ptr = len & 15;
  len -= ptr;
  if (encrypt)
  {
    (*ctx->bctx)->decrypt(ctx->bctx, ctx->ctr, ctx->cbcmac, dbuf, len);
  }
  else
  {
    (*ctx->bctx)->encrypt(ctx->bctx, ctx->ctr, ctx->cbcmac, dbuf, len);
  }
  dbuf += len;
  if (ptr != 0)
  {
    size_t u;
    memset(ctx->buf, 0, sizeof(ctx->buf));
    (*ctx->bctx)->ctr(ctx->bctx, ctx->ctr, ctx->buf, sizeof(ctx->buf));
    if (encrypt)
    {
      for (u = 0; u < ptr; u++)
      {
        unsigned int w;
        unsigned int x;
        w = ctx->buf[u];
        x = dbuf[u];
        ctx->buf[u] = x;
        dbuf[u] = w ^ x;
      }

    }
    else
    {
      for (u = 0; u < ptr; u++)
      {
        unsigned int w;
        w = ctx->buf[u] ^ dbuf[u];
        dbuf[u] = w;
        ctx->buf[u] = w;
      }

    }
  }
  ctx->ptr = ptr;
}

