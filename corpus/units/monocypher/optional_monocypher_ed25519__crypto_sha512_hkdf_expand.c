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
void crypto_sha512_hkdf_expand(u8 *okm, size_t okm_size, const u8 *prk, size_t prk_size, const u8 *info, size_t info_size)
{
  int not_first = 0;
  u8 ctr = 1;
  u8 blk[64];
  while (okm_size > 0)
  {
    size_t out_size = (okm_size <= (sizeof(blk))) ? (okm_size) : (sizeof(blk));
    crypto_sha512_hmac_ctx ctx;
    crypto_sha512_hmac_init(&ctx, prk, prk_size);
    if (not_first)
    {
      crypto_sha512_hmac_update(&ctx, blk, sizeof(blk));
    }
    crypto_sha512_hmac_update(&ctx, info, info_size);
    crypto_sha512_hmac_update(&ctx, &ctr, 1);
    crypto_sha512_hmac_final(&ctx, blk);
    for (size_t _i_ = 0; _i_ < out_size; _i_++)
      okm[_i_] = blk[_i_];

    not_first = 1;
    okm += out_size;
    okm_size -= out_size;
    ctr++;
  }

}

