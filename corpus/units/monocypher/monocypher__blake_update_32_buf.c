typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
typedef struct 
{
  uint64_t hash[8];
  uint64_t input_offset[2];
  uint64_t input[16];
  size_t input_idx;
  size_t hash_size;
} crypto_blake2b_ctx;
void crypto_blake2b_update(crypto_blake2b_ctx *ctx, const uint8_t *message, size_t message_size);
typedef uint8_t u8;
typedef uint32_t u32;
static void store32_le(u8 out[4], u32 in)
{
  out[0] = in & 0xff;
  out[1] = (in >> 8) & 0xff;
  out[2] = (in >> 16) & 0xff;
  out[3] = (in >> 24) & 0xff;
}

static void blake_update_32(crypto_blake2b_ctx *ctx, u32 input)
{
  u8 buf[4];
  store32_le(buf, input);
  crypto_blake2b_update(ctx, buf, 4);
  crypto_wipe(buf, sizeof(buf));
}

void blake_update_32_buf(crypto_blake2b_ctx *ctx, const u8 *buf, u32 size)
{
  blake_update_32(ctx, size);
  crypto_blake2b_update(ctx, buf, size);
}

