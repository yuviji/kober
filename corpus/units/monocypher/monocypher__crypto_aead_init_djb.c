typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t counter;
  uint8_t key[32];
  uint8_t nonce[8];
} crypto_aead_ctx;
typedef uint8_t u8;
void crypto_aead_init_djb(crypto_aead_ctx *ctx, const u8 key[32], const u8 nonce[8])
{
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    ctx->key[_i_] = key[_i_];

  for (size_t _i_ = 0; _i_ < 8; _i_++)
    ctx->nonce[_i_] = nonce[_i_];

  ctx->counter = 0;
}

