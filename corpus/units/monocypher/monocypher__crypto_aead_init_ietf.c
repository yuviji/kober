typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t counter;
  uint8_t key[32];
  uint8_t nonce[8];
} crypto_aead_ctx;
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

void crypto_aead_init_ietf(crypto_aead_ctx *ctx, const u8 key[32], const u8 nonce[12])
{
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    ctx->key[_i_] = key[_i_];

  for (size_t _i_ = 0; _i_ < 8; _i_++)
    ctx->nonce[_i_] = (nonce + 4)[_i_];

  ctx->counter = ((u64) load32_le(nonce)) << 32;
}

