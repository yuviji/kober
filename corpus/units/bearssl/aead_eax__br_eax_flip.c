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
static void omac_start(br_eax_context *ctx, unsigned int val)
{
  memset(ctx->cbcmac, 0, sizeof(ctx->cbcmac));
  memset(ctx->buf, 0, sizeof(ctx->buf));
  ctx->buf[15] = val;
  ctx->ptr = 16;
}

static void do_pad(br_eax_context *ctx)
{
  unsigned char *pad;
  size_t ptr;
  size_t u;
  ptr = ctx->ptr;
  if (ptr == 16)
  {
    pad = ctx->L2;
  }
  else
  {
    ctx->buf[ptr++] = 0x80;
    memset(ctx->buf + ptr, 0x00, 16 - ptr);
    pad = ctx->L4;
  }
  for (u = 0; u < (sizeof(ctx->buf)); u++)
  {
    ctx->buf[u] ^= pad[u];
  }

  (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, ctx->buf, sizeof(ctx->buf));
}

void br_eax_flip(br_eax_context *ctx)
{
  int from_capture;
  from_capture = ctx->head[0];
  do_pad(ctx);
  memcpy(ctx->head, ctx->cbcmac, sizeof(ctx->cbcmac));
  if (from_capture)
  {
    memcpy(ctx->cbcmac, ctx->ctr, sizeof(ctx->cbcmac));
    ctx->ptr = 0;
  }
  else
  {
    omac_start(ctx, 2);
  }
  memcpy(ctx->ctr, ctx->nonce, sizeof(ctx->nonce));
}

