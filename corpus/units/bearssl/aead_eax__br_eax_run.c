typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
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
  const br_block_ctrcbc_class **bctx;
  unsigned char L2[16];
  unsigned char L4[16];
  unsigned char nonce[16];
  unsigned char head[16];
  unsigned char ctr[16];
  unsigned char cbcmac[16];
  unsigned char buf[16];
  size_t ptr;
} br_eax_context;
void br_eax_run(br_eax_context *ctx, int encrypt, void *data, size_t len)
{
  unsigned char *dbuf;
  size_t ptr;
  if (len == 0)
  {
    return;
  }
  dbuf = data;
  ptr = ctx->ptr;
  if ((ptr != 0) && (ptr != 16))
  {
    size_t u;
    size_t clen;
    clen = 16 - ptr;
    if (len <= clen)
    {
      clen = len;
    }
    if (encrypt)
    {
      for (u = 0; u < clen; u++)
      {
        ctx->buf[ptr + u] ^= dbuf[u];
      }

      memcpy(dbuf, ctx->buf + ptr, clen);
    }
    else
    {
      for (u = 0; u < clen; u++)
      {
        unsigned int dx;
        unsigned int sx;
        sx = ctx->buf[ptr + u];
        dx = dbuf[u];
        ctx->buf[ptr + u] = dx;
        dbuf[u] = sx ^ dx;
      }

    }
    if (len <= clen)
    {
      ctx->ptr = ptr + clen;
      return;
    }
    dbuf += clen;
    len -= clen;
  }
  if (ptr != 0)
  {
    (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, ctx->buf, sizeof(ctx->buf));
  }
  ptr = len & ((size_t) 15);
  if (ptr == 0)
  {
    len -= 16;
    ptr = 16;
  }
  else
  {
    len -= ptr;
  }
  if (encrypt)
  {
    (*ctx->bctx)->encrypt(ctx->bctx, ctx->ctr, ctx->cbcmac, dbuf, len);
  }
  else
  {
    (*ctx->bctx)->decrypt(ctx->bctx, ctx->ctr, ctx->cbcmac, dbuf, len);
  }
  dbuf += len;
  memset(ctx->buf, 0, sizeof(ctx->buf));
  (*ctx->bctx)->ctr(ctx->bctx, ctx->ctr, ctx->buf, sizeof(ctx->buf));
  if (encrypt)
  {
    size_t u;
    for (u = 0; u < ptr; u++)
    {
      ctx->buf[u] ^= dbuf[u];
    }

    memcpy(dbuf, ctx->buf, ptr);
  }
  else
  {
    size_t u;
    for (u = 0; u < ptr; u++)
    {
      unsigned int dx;
      unsigned int sx;
      sx = ctx->buf[u];
      dx = dbuf[u];
      ctx->buf[u] = dx;
      dbuf[u] = sx ^ dx;
    }

  }
  ctx->ptr = ptr;
}

