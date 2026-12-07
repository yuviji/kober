typedef unsigned long size_t;
typedef int int32_t;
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
size_t br_ccm_get_tag(br_ccm_context *ctx, void *tag);
inline static uint32_t EQ0(int32_t x)
{
  uint32_t q;
  q = (uint32_t) x;
  return (~(q | (-q))) >> 31;
}

uint32_t br_ccm_check_tag(br_ccm_context *ctx, const void *tag)
{
  unsigned char tmp[16];
  size_t u;
  size_t tag_len;
  uint32_t z;
  tag_len = br_ccm_get_tag(ctx, tmp);
  z = 0;
  for (u = 0; u < tag_len; u++)
  {
    z |= tmp[u] ^ ((const unsigned char *) tag)[u];
  }

  return EQ0(z);
}

