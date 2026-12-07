typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t counter;
  uint8_t key[32];
  uint8_t nonce[8];
} crypto_aead_ctx;
void crypto_chacha20_h(uint8_t out[32], const uint8_t key[32], const uint8_t in[16]);
typedef uint8_t u8;
void crypto_aead_init_x(crypto_aead_ctx *ctx, const u8 key[32], const u8 nonce[24])
{
  crypto_chacha20_h(ctx->key, key, nonce);
  for (size_t _i_ = 0; _i_ < 8; _i_++)
    ctx->nonce[_i_] = (nonce + 16)[_i_];

  ctx->counter = 0;
}

