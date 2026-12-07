typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
typedef struct 
{
  uint64_t counter;
  uint8_t key[32];
  uint8_t nonce[8];
} crypto_aead_ctx;
void crypto_aead_init_x(crypto_aead_ctx *ctx, const uint8_t key[32], const uint8_t nonce[24]);
int crypto_aead_read(crypto_aead_ctx *ctx, uint8_t *plain_text, const uint8_t mac[16], const uint8_t *ad, size_t ad_size, const uint8_t *cipher_text, size_t text_size);
typedef uint8_t u8;
int crypto_aead_unlock(u8 *plain_text, const u8 mac[16], const u8 key[32], const u8 nonce[24], const u8 *ad, size_t ad_size, const u8 *cipher_text, size_t text_size)
{
  crypto_aead_ctx ctx;
  crypto_aead_init_x(&ctx, key, nonce);
  int mismatch = crypto_aead_read(&ctx, plain_text, mac, ad, ad_size, cipher_text, text_size);
  crypto_wipe(&ctx, sizeof(ctx));
  return mismatch;
}

