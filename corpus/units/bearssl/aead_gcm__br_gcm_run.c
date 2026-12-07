typedef unsigned long size_t;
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
void br_gcm_run(br_gcm_context *ctx, int encrypt, void *data, size_t len)
{
  unsigned char *buf;
  size_t ptr;
  size_t dlen;
  buf = data;
  ptr = ((size_t) ctx->count_ctr) & ((size_t) 15);
  if (ptr != 0)
  {
    size_t u;
    size_t clen;
    clen = 16 - ptr;
    if (len < clen)
    {
      clen = len;
    }
    for (u = 0; u < clen; u++)
    {
      unsigned int x;
      unsigned int y;
      x = buf[u];
      y = x ^ ctx->buf[ptr + u];
      ctx->buf[ptr + u] = (encrypt) ? (y) : (x);
      buf[u] = y;
    }

    ctx->count_ctr += (uint64_t) clen;
    buf += clen;
    len -= clen;
    if ((ptr + clen) < 16)
    {
      return;
    }
    ctx->gh(ctx->y, ctx->h, ctx->buf, 16);
  }
  dlen = len & (~((size_t) 15));
  if (!encrypt)
  {
    ctx->gh(ctx->y, ctx->h, buf, dlen);
  }
  ctx->jc = (*ctx->bctx)->run(ctx->bctx, ctx->j0_1, ctx->jc, buf, dlen);
  if (encrypt)
  {
    ctx->gh(ctx->y, ctx->h, buf, dlen);
  }
  buf += dlen;
  len -= dlen;
  ctx->count_ctr += (uint64_t) dlen;
  if (len > 0)
  {
    size_t u;
    memset(ctx->buf, 0, sizeof(ctx->buf));
    ctx->jc = (*ctx->bctx)->run(ctx->bctx, ctx->j0_1, ctx->jc, ctx->buf, 16);
    for (u = 0; u < len; u++)
    {
      unsigned int x;
      unsigned int y;
      x = buf[u];
      y = x ^ ctx->buf[u];
      ctx->buf[u] = (encrypt) ? (y) : (x);
      buf[u] = y;
    }

    ctx->count_ctr += (uint64_t) len;
  }
}

