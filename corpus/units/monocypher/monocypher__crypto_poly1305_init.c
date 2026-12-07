typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef struct 
{
  uint8_t c[16];
  size_t c_idx;
  uint32_t r[4];
  uint32_t pad[4];
  uint32_t h[5];
} crypto_poly1305_ctx;
typedef uint8_t u8;
typedef uint32_t u32;
static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static void load32_le_buf(u32 *dst, const u8 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    dst[i] = load32_le(src + (i * 4));
  }

}

void crypto_poly1305_init(crypto_poly1305_ctx *ctx, const u8 key[32])
{
  for (size_t _i_ = 0; _i_ < 5; _i_++)
    ctx->h[_i_] = 0;

  ctx->c_idx = 0;
  load32_le_buf(ctx->r, key, 4);
  load32_le_buf(ctx->pad, key + 16, 4);
  for (size_t i = 0; i < 1; i++)
  {
    ctx->r[i] &= 0x0fffffff;
  }

  for (size_t i = 1; i < 4; i++)
  {
    ctx->r[i] &= 0x0ffffffc;
  }

}

