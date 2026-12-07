typedef unsigned long size_t;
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
void br_eax_reset(br_eax_context *ctx, const void *nonce, size_t len);
void br_eax_aad_inject(br_eax_context *ctx, const void *data, size_t len);
void br_eax_flip(br_eax_context *ctx);
void br_eax_run(br_eax_context *ctx, int encrypt, void *data, size_t len);
void br_eax_get_tag(br_eax_context *ctx, void *tag);
uint32_t br_eax_check_tag(br_eax_context *ctx, const void *tag);
void br_eax_get_tag_trunc(br_eax_context *ctx, void *tag, size_t len);
uint32_t br_eax_check_tag_trunc(br_eax_context *ctx, const void *tag, size_t len);
extern const br_aead_class br_eax_vtable;
static void double_gf128(unsigned char *dst, const unsigned char *src)
{
  unsigned int cc;
  int i;
  cc = 0x87 & (-(((unsigned int) src[0]) >> 7));
  for (i = 15; i >= 0; i--)
  {
    unsigned int z;
    z = (src[i] << 1) ^ cc;
    cc = z >> 8;
    dst[i] = (unsigned char) z;
  }

}

void br_eax_init(br_eax_context *ctx, const br_block_ctrcbc_class **bctx)
{
  unsigned char tmp[16];
  unsigned char iv[16];
  ctx->vtable = &br_eax_vtable;
  ctx->bctx = bctx;
  memset(tmp, 0, sizeof(tmp));
  memset(iv, 0, sizeof(iv));
  (*bctx)->ctr(bctx, iv, tmp, sizeof(tmp));
  double_gf128(ctx->L2, tmp);
  double_gf128(ctx->L4, ctx->L2);
}

const br_aead_class br_eax_vtable = {16, (void (*)(const br_aead_class **, const void *, size_t)) (&br_eax_reset), (void (*)(const br_aead_class **, const void *, size_t)) (&br_eax_aad_inject), (void (*)(const br_aead_class **)) (&br_eax_flip), (void (*)(const br_aead_class **, int, void *, size_t)) (&br_eax_run), (void (*)(const br_aead_class **, void *)) (&br_eax_get_tag), (uint32_t (*)(const br_aead_class **, const void *)) (&br_eax_check_tag), (void (*)(const br_aead_class **, void *, size_t)) (&br_eax_get_tag_trunc), (uint32_t (*)(const br_aead_class **, const void *, size_t)) (&br_eax_check_tag_trunc)};
