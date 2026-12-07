typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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
typedef uint64_t u64;
static size_t gap(size_t x, size_t pow_2)
{
  return ((~x) + 1) & (pow_2 - 1);
}

static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static void poly_blocks(crypto_poly1305_ctx *ctx, const u8 *in, size_t nb_blocks, unsigned int end)
{
  const u32 r0 = ctx->r[0];
  const u32 r1 = ctx->r[1];
  const u32 r2 = ctx->r[2];
  const u32 r3 = ctx->r[3];
  const u32 rr0 = (r0 >> 2) * 5;
  const u32 rr1 = (r1 >> 2) + r1;
  const u32 rr2 = (r2 >> 2) + r2;
  const u32 rr3 = (r3 >> 2) + r3;
  const u32 rr4 = r0 & 3;
  u32 h0 = ctx->h[0];
  u32 h1 = ctx->h[1];
  u32 h2 = ctx->h[2];
  u32 h3 = ctx->h[3];
  u32 h4 = ctx->h[4];
  for (size_t i = 0; i < nb_blocks; i++)
  {
    const u64 s0 = ((u64) h0) + load32_le(in);
    in += 4;
    const u64 s1 = ((u64) h1) + load32_le(in);
    in += 4;
    const u64 s2 = ((u64) h2) + load32_le(in);
    in += 4;
    const u64 s3 = ((u64) h3) + load32_le(in);
    in += 4;
    const u32 s4 = h4 + end;
    const u64 x0 = ((((s0 * r0) + (s1 * rr3)) + (s2 * rr2)) + (s3 * rr1)) + (s4 * rr0);
    const u64 x1 = ((((s0 * r1) + (s1 * r0)) + (s2 * rr3)) + (s3 * rr2)) + (s4 * rr1);
    const u64 x2 = ((((s0 * r2) + (s1 * r1)) + (s2 * r0)) + (s3 * rr3)) + (s4 * rr2);
    const u64 x3 = ((((s0 * r3) + (s1 * r2)) + (s2 * r1)) + (s3 * r0)) + (s4 * rr3);
    const u32 x4 = s4 * rr4;
    const u32 u5 = x4 + (x3 >> 32);
    const u64 u0 = ((u5 >> 2) * 5) + (x0 & 0xffffffff);
    const u64 u1 = ((u0 >> 32) + (x1 & 0xffffffff)) + (x0 >> 32);
    const u64 u2 = ((u1 >> 32) + (x2 & 0xffffffff)) + (x1 >> 32);
    const u64 u3 = ((u2 >> 32) + (x3 & 0xffffffff)) + (x2 >> 32);
    const u32 u4 = (u3 >> 32) + (u5 & 3);
    h0 = u0 & 0xffffffff;
    h1 = u1 & 0xffffffff;
    h2 = u2 & 0xffffffff;
    h3 = u3 & 0xffffffff;
    h4 = u4;
  }

  ctx->h[0] = h0;
  ctx->h[1] = h1;
  ctx->h[2] = h2;
  ctx->h[3] = h3;
  ctx->h[4] = h4;
}

void crypto_poly1305_update(crypto_poly1305_ctx *ctx, const u8 *message, size_t message_size)
{
  if (message_size == 0)
  {
    return;
  }
  size_t aligned = (gap(ctx->c_idx, 16) <= message_size) ? (gap(ctx->c_idx, 16)) : (message_size);
  for (size_t i = 0; i < aligned; i++)
  {
    ctx->c[ctx->c_idx] = *message;
    ctx->c_idx++;
    message++;
    message_size--;
  }

  if (ctx->c_idx == 16)
  {
    poly_blocks(ctx, ctx->c, 1, 1);
    ctx->c_idx = 0;
  }
  size_t nb_blocks = message_size >> 4;
  poly_blocks(ctx, message, nb_blocks, 1);
  message += nb_blocks << 4;
  message_size &= 15;
  for (size_t i = 0; i < message_size; i++)
  {
    ctx->c[ctx->c_idx] = message[i];
    ctx->c_idx++;
  }

}

