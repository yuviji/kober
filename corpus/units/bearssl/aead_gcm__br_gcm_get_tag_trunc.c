typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
void br_gcm_get_tag(br_gcm_context *ctx, void *tag);
void br_gcm_get_tag_trunc(br_gcm_context *ctx, void *tag, size_t len)
{
  unsigned char tmp[16];
  br_gcm_get_tag(ctx, tmp);
  memcpy(tag, tmp, len);
}

