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
void crypto_sha512_init(crypto_sha512_ctx *ctx);
void crypto_sha512_update(crypto_sha512_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_sha512(uint8_t hash[64], const uint8_t *message, size_t message_size);
typedef uint8_t u8;
void crypto_sha512_hmac_init(crypto_sha512_hmac_ctx *ctx, const u8 *key, size_t key_size)
{
  if (key_size > 128)
  {
    crypto_sha512(ctx->key, key, key_size);
    key = ctx->key;
    key_size = 64;
  }
  for (size_t i = 0; i < key_size; i++)
  {
    ctx->key[i] = key[i] ^ 0x36;
  }

  for (size_t i = key_size; i < 128; i++)
  {
    ctx->key[i] = 0x36;
  }

  crypto_sha512_init(&ctx->ctx);
  crypto_sha512_update(&ctx->ctx, ctx->key, 128);
}

