typedef unsigned long size_t;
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
  const br_block_ctrcbc_class *vtable;
  uint32_t skey[60];
  unsigned int num_rounds;
} br_aes_big_ctrcbc_keys;
void br_aes_big_encrypt(unsigned int num_rounds, const uint32_t *skey, void *data);
static void xorbuf(void *dst, const void *src, size_t len)
{
  unsigned char *d;
  const unsigned char *s;
  d = dst;
  s = src;
  while ((len--) > 0)
  {
    *(d++) ^= *(s++);
  }

}

void br_aes_big_ctrcbc_mac(const br_aes_big_ctrcbc_keys *ctx, void *cbcmac, const void *data, size_t len)
{
  const unsigned char *buf;
  buf = data;
  while (len > 0)
  {
    xorbuf(cbcmac, buf, 16);
    br_aes_big_encrypt(ctx->num_rounds, ctx->skey, cbcmac);
    buf += 16;
    len -= 16;
  }

}

