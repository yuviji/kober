typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t hash[8];
  uint64_t input[16];
  uint64_t input_size[2];
  size_t input_idx;
} crypto_sha512_ctx;
typedef struct 
{
  uint8_t key[128];
  crypto_sha512_ctx ctx;
} crypto_sha512_hmac_ctx;
void crypto_sha512_hmac_init(crypto_sha512_hmac_ctx *ctx, const uint8_t *key, size_t key_size);
void crypto_sha512_hmac_update(crypto_sha512_hmac_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_sha512_hmac_final(crypto_sha512_hmac_ctx *ctx, uint8_t hmac[64]);
typedef uint8_t u8;
void crypto_sha512_hmac(u8 hmac[64], const u8 *key, size_t key_size, const u8 *message, size_t message_size)
{
  crypto_sha512_hmac_ctx ctx;
  crypto_sha512_hmac_init(&ctx, key, key_size);
  crypto_sha512_hmac_update(&ctx, message, message_size);
  crypto_sha512_hmac_final(&ctx, hmac);
}

