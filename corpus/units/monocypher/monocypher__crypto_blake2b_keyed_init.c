typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t hash[8];
  uint64_t input_offset[2];
  uint64_t input[16];
  size_t input_idx;
  size_t hash_size;
} crypto_blake2b_ctx;
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static u64 load64_le(const u8 s[8])
{
  return load32_le(s) | (((u64) load32_le(s + 4)) << 32);
}

static void load64_le_buf(u64 *dst, const u8 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    dst[i] = load64_le(src + (i * 8));
  }

}

static const u64 iv[8] = {0x6a09e667f3bcc908, 0xbb67ae8584caa73b, 0x3c6ef372fe94f82b, 0xa54ff53a5f1d36f1, 0x510e527fade682d1, 0x9b05688c2b3e6c1f, 0x1f83d9abfb41bd6b, 0x5be0cd19137e2179};
void crypto_blake2b_keyed_init(crypto_blake2b_ctx *ctx, size_t hash_size, const u8 *key, size_t key_size)
{
  for (size_t _i_ = 0; _i_ < 8; _i_++)
    ctx->hash[_i_] = iv[_i_];

  ctx->hash[0] ^= (0x01010000 ^ (key_size << 8)) ^ hash_size;
  ctx->input_offset[0] = 0;
  ctx->input_offset[1] = 0;
  ctx->hash_size = hash_size;
  ctx->input_idx = 0;
  for (size_t _i_ = 0; _i_ < 16; _i_++)
    ctx->input[_i_] = 0;

  if (key_size > 0)
  {
    u8 key_block[128] = {0};
    for (size_t _i_ = 0; _i_ < key_size; _i_++)
      key_block[_i_] = key[_i_];

    load64_le_buf(ctx->input, key_block, 16);
    ctx->input_idx = 128;
  }
}

