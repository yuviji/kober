typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
static void do_cbcmac_chunk(br_eax_context *ctx, const void *data, size_t len)
{
  size_t ptr;
  if (len == 0)
  {
    return;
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
  if (ctx->ptr == 16)
  {
    (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, ctx->buf, sizeof(ctx->buf));
  }
  (*ctx->bctx)->mac(ctx->bctx, ctx->cbcmac, data, len);
  memcpy(ctx->buf, ((const unsigned char *) data) + len, ptr);
  ctx->ptr = ptr;
}

void br_eax_aad_inject(br_eax_context *ctx, const void *data, size_t len)
{
  size_t ptr;
  ptr = ctx->ptr;
  if (ptr < 16)
  {
    size_t clen;
    clen = 16 - ptr;
    if (len <= clen)
    {
      memcpy(ctx->buf + ptr, data, len);
      ctx->ptr = ptr + len;
      return;
    }
    memcpy(ctx->buf + ptr, data, clen);
    data = ((const unsigned char *) data) + clen;
    len -= clen;
  }
  do_cbcmac_chunk(ctx, data, len);
}

