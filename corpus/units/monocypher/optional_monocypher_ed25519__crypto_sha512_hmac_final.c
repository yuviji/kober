typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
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
void crypto_sha512_final(crypto_sha512_ctx *ctx, uint8_t hash[64]);
typedef uint8_t u8;
void crypto_sha512_hmac_final(crypto_sha512_hmac_ctx *ctx, u8 hmac[64])
{
  crypto_sha512_final(&ctx->ctx, hmac);
  for (size_t i = 0; i < 128; i++)
  {
    ctx->key[i] ^= 0x36 ^ 0x5c;
  }

  crypto_sha512_init(&ctx->ctx);
  crypto_sha512_update(&ctx->ctx, ctx->key, 128);
  crypto_sha512_update(&ctx->ctx, hmac, 64);
  crypto_sha512_final(&ctx->ctx, hmac);
  crypto_wipe(ctx, sizeof(*ctx));
}

