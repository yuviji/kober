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
void br_gcm_reset(br_gcm_context *ctx, const void *iv, size_t len);
void br_gcm_aad_inject(br_gcm_context *ctx, const void *data, size_t len);
void br_gcm_flip(br_gcm_context *ctx);
void br_gcm_run(br_gcm_context *ctx, int encrypt, void *data, size_t len);
void br_gcm_get_tag(br_gcm_context *ctx, void *tag);
uint32_t br_gcm_check_tag(br_gcm_context *ctx, const void *tag);
void br_gcm_get_tag_trunc(br_gcm_context *ctx, void *tag, size_t len);
uint32_t br_gcm_check_tag_trunc(br_gcm_context *ctx, const void *tag, size_t len);
extern const br_aead_class br_gcm_vtable;
void br_gcm_init(br_gcm_context *ctx, const br_block_ctr_class **bctx, br_ghash gh)
{
  unsigned char iv[12];
  ctx->vtable = &br_gcm_vtable;
  ctx->bctx = bctx;
  ctx->gh = gh;
  memset(ctx->h, 0, sizeof(ctx->h));
  memset(iv, 0, sizeof(iv));
  (*bctx)->run(bctx, iv, 0, ctx->h, sizeof(ctx->h));
}

const br_aead_class br_gcm_vtable = {16, (void (*)(const br_aead_class **, const void *, size_t)) (&br_gcm_reset), (void (*)(const br_aead_class **, const void *, size_t)) (&br_gcm_aad_inject), (void (*)(const br_aead_class **)) (&br_gcm_flip), (void (*)(const br_aead_class **, int, void *, size_t)) (&br_gcm_run), (void (*)(const br_aead_class **, void *)) (&br_gcm_get_tag), (uint32_t (*)(const br_aead_class **, const void *)) (&br_gcm_check_tag), (void (*)(const br_aead_class **, void *, size_t)) (&br_gcm_get_tag_trunc), (uint32_t (*)(const br_aead_class **, const void *, size_t)) (&br_gcm_check_tag_trunc)};
