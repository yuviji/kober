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
void br_aes_big_ctrcbc_ctr(const br_aes_big_ctrcbc_keys *ctx, void *ctr, void *data, size_t len);
void br_aes_big_ctrcbc_mac(const br_aes_big_ctrcbc_keys *ctx, void *cbcmac, const void *data, size_t len);
void br_aes_big_ctrcbc_encrypt(const br_aes_big_ctrcbc_keys *ctx, void *ctr, void *cbcmac, void *data, size_t len)
{
  br_aes_big_ctrcbc_ctr(ctx, ctr, data, len);
  br_aes_big_ctrcbc_mac(ctx, cbcmac, data, len);
}

