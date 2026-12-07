typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
void crypto_blake2b(uint8_t *hash, size_t hash_size, const uint8_t *message, size_t message_size);
typedef struct 
{
  uint64_t hash[8];
  uint64_t input_offset[2];
  uint64_t input[16];
  size_t input_idx;
  size_t hash_size;
} crypto_blake2b_ctx;
void crypto_blake2b_init(crypto_blake2b_ctx *ctx, size_t hash_size);
void crypto_blake2b_update(crypto_blake2b_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_blake2b_final(crypto_blake2b_ctx *ctx, uint8_t *hash);
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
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

void extended_hash(u8 *digest, u32 digest_size, const u8 *input, u32 input_size)
{
  crypto_blake2b_ctx ctx;
  crypto_blake2b_init(&ctx, (digest_size <= 64) ? (digest_size) : (64));
  blake_update_32(&ctx, digest_size);
  crypto_blake2b_update(&ctx, input, input_size);
  crypto_blake2b_final(&ctx, digest);
  if (digest_size > 64)
  {
    u32 r = ((u32) ((((u64) digest_size) + 31) >> 5)) - 2;
    u32 i = 1;
    u32 in = 0;
    u32 out = 32;
    while (i < r)
    {
      crypto_blake2b(digest + out, 64, digest + in, 64);
      i += 1;
      in += 32;
      out += 32;
    }

    crypto_blake2b(digest + out, digest_size - (32 * r), digest + in, 64);
  }
}

