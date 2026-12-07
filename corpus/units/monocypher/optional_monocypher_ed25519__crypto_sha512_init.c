typedef unsigned long size_t;
typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t hash[8];
  uint64_t input[16];
  uint64_t input_size[2];
  size_t input_idx;
} crypto_sha512_ctx;
void crypto_sha512_init(crypto_sha512_ctx *ctx)
{
  ctx->hash[0] = 0x6a09e667f3bcc908;
  ctx->hash[1] = 0xbb67ae8584caa73b;
  ctx->hash[2] = 0x3c6ef372fe94f82b;
  ctx->hash[3] = 0xa54ff53a5f1d36f1;
  ctx->hash[4] = 0x510e527fade682d1;
  ctx->hash[5] = 0x9b05688c2b3e6c1f;
  ctx->hash[6] = 0x1f83d9abfb41bd6b;
  ctx->hash[7] = 0x5be0cd19137e2179;
  ctx->input_size[0] = 0;
  ctx->input_size[1] = 0;
  ctx->input_idx = 0;
  for (size_t _i_ = 0; _i_ < 16; _i_++)
    ctx->input[_i_] = 0;

}

