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
typedef struct 
{
  uint32_t algorithm;
  uint32_t nb_blocks;
  uint32_t nb_passes;
  uint32_t nb_lanes;
} crypto_argon2_config;
typedef struct 
{
  const uint8_t *pass;
  const uint8_t *salt;
  uint32_t pass_size;
  uint32_t salt_size;
} crypto_argon2_inputs;
typedef struct 
{
  const uint8_t *key;
  const uint8_t *ad;
  uint32_t key_size;
  uint32_t ad_size;
} crypto_argon2_extras;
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

static void store32_le(u8 out[4], u32 in)
{
  out[0] = in & 0xff;
  out[1] = (in >> 8) & 0xff;
  out[2] = (in >> 16) & 0xff;
  out[3] = (in >> 24) & 0xff;
}

static void store64_le(u8 out[8], u64 in)
{
  store32_le(out, (u32) in);
  store32_le(out + 4, in >> 32);
}

static void load64_le_buf(u64 *dst, const u8 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    dst[i] = load64_le(src + (i * 8));
  }

}

static void store64_le_buf(u8 *dst, const u64 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    store64_le(dst + (i * 8), src[i]);
  }

}

static u64 rotr64(u64 x, u64 n)
{
  return (x >> n) ^ (x << (64 - n));
}

typedef struct 
{
  u64 a[128];
} blk;
static void blake_update_32(crypto_blake2b_ctx *ctx, u32 input)
{
  u8 buf[4];
  store32_le(buf, input);
  crypto_blake2b_update(ctx, buf, 4);
  crypto_wipe(buf, sizeof(buf));
}

static void blake_update_32_buf(crypto_blake2b_ctx *ctx, const u8 *buf, u32 size)
{
  blake_update_32(ctx, size);
  crypto_blake2b_update(ctx, buf, size);
}

static void copy_block(blk *o, const blk *in)
{
  for (size_t i = 0; i < 128; i++)
    o->a[i] = in->a[i];

}

static void xor_block(blk *o, const blk *in)
{
  for (size_t i = 0; i < 128; i++)
    o->a[i] ^= in->a[i];

}

static void extended_hash(u8 *digest, u32 digest_size, const u8 *input, u32 input_size)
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

static void g_rounds(blk *b)
{
  for (int i = 0; i < 128; i += 16)
  {
    b->a[i] += b->a[i + 4] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 4]))) << 1);
    b->a[i + 12] ^= b->a[i];
    b->a[i + 12] = rotr64(b->a[i + 12], 32);
    b->a[i + 8] += b->a[i + 12] + ((((u64) ((u32) b->a[i + 8])) * ((u64) ((u32) b->a[i + 12]))) << 1);
    b->a[i + 4] ^= b->a[i + 8];
    b->a[i + 4] = rotr64(b->a[i + 4], 24);
    b->a[i] += b->a[i + 4] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 4]))) << 1);
    b->a[i + 12] ^= b->a[i];
    b->a[i + 12] = rotr64(b->a[i + 12], 16);
    b->a[i + 8] += b->a[i + 12] + ((((u64) ((u32) b->a[i + 8])) * ((u64) ((u32) b->a[i + 12]))) << 1);
    b->a[i + 4] ^= b->a[i + 8];
    b->a[i + 4] = rotr64(b->a[i + 4], 63);
    b->a[i + 1] += b->a[i + 5] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 5]))) << 1);
    b->a[i + 13] ^= b->a[i + 1];
    b->a[i + 13] = rotr64(b->a[i + 13], 32);
    b->a[i + 9] += b->a[i + 13] + ((((u64) ((u32) b->a[i + 9])) * ((u64) ((u32) b->a[i + 13]))) << 1);
    b->a[i + 5] ^= b->a[i + 9];
    b->a[i + 5] = rotr64(b->a[i + 5], 24);
    b->a[i + 1] += b->a[i + 5] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 5]))) << 1);
    b->a[i + 13] ^= b->a[i + 1];
    b->a[i + 13] = rotr64(b->a[i + 13], 16);
    b->a[i + 9] += b->a[i + 13] + ((((u64) ((u32) b->a[i + 9])) * ((u64) ((u32) b->a[i + 13]))) << 1);
    b->a[i + 5] ^= b->a[i + 9];
    b->a[i + 5] = rotr64(b->a[i + 5], 63);
    b->a[i + 2] += b->a[i + 6] + ((((u64) ((u32) b->a[i + 2])) * ((u64) ((u32) b->a[i + 6]))) << 1);
    b->a[i + 14] ^= b->a[i + 2];
    b->a[i + 14] = rotr64(b->a[i + 14], 32);
    b->a[i + 10] += b->a[i + 14] + ((((u64) ((u32) b->a[i + 10])) * ((u64) ((u32) b->a[i + 14]))) << 1);
    b->a[i + 6] ^= b->a[i + 10];
    b->a[i + 6] = rotr64(b->a[i + 6], 24);
    b->a[i + 2] += b->a[i + 6] + ((((u64) ((u32) b->a[i + 2])) * ((u64) ((u32) b->a[i + 6]))) << 1);
    b->a[i + 14] ^= b->a[i + 2];
    b->a[i + 14] = rotr64(b->a[i + 14], 16);
    b->a[i + 10] += b->a[i + 14] + ((((u64) ((u32) b->a[i + 10])) * ((u64) ((u32) b->a[i + 14]))) << 1);
    b->a[i + 6] ^= b->a[i + 10];
    b->a[i + 6] = rotr64(b->a[i + 6], 63);
    b->a[i + 3] += b->a[i + 7] + ((((u64) ((u32) b->a[i + 3])) * ((u64) ((u32) b->a[i + 7]))) << 1);
    b->a[i + 15] ^= b->a[i + 3];
    b->a[i + 15] = rotr64(b->a[i + 15], 32);
    b->a[i + 11] += b->a[i + 15] + ((((u64) ((u32) b->a[i + 11])) * ((u64) ((u32) b->a[i + 15]))) << 1);
    b->a[i + 7] ^= b->a[i + 11];
    b->a[i + 7] = rotr64(b->a[i + 7], 24);
    b->a[i + 3] += b->a[i + 7] + ((((u64) ((u32) b->a[i + 3])) * ((u64) ((u32) b->a[i + 7]))) << 1);
    b->a[i + 15] ^= b->a[i + 3];
    b->a[i + 15] = rotr64(b->a[i + 15], 16);
    b->a[i + 11] += b->a[i + 15] + ((((u64) ((u32) b->a[i + 11])) * ((u64) ((u32) b->a[i + 15]))) << 1);
    b->a[i + 7] ^= b->a[i + 11];
    b->a[i + 7] = rotr64(b->a[i + 7], 63);
    b->a[i] += b->a[i + 5] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 5]))) << 1);
    b->a[i + 15] ^= b->a[i];
    b->a[i + 15] = rotr64(b->a[i + 15], 32);
    b->a[i + 10] += b->a[i + 15] + ((((u64) ((u32) b->a[i + 10])) * ((u64) ((u32) b->a[i + 15]))) << 1);
    b->a[i + 5] ^= b->a[i + 10];
    b->a[i + 5] = rotr64(b->a[i + 5], 24);
    b->a[i] += b->a[i + 5] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 5]))) << 1);
    b->a[i + 15] ^= b->a[i];
    b->a[i + 15] = rotr64(b->a[i + 15], 16);
    b->a[i + 10] += b->a[i + 15] + ((((u64) ((u32) b->a[i + 10])) * ((u64) ((u32) b->a[i + 15]))) << 1);
    b->a[i + 5] ^= b->a[i + 10];
    b->a[i + 5] = rotr64(b->a[i + 5], 63);
    b->a[i + 1] += b->a[i + 6] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 6]))) << 1);
    b->a[i + 12] ^= b->a[i + 1];
    b->a[i + 12] = rotr64(b->a[i + 12], 32);
    b->a[i + 11] += b->a[i + 12] + ((((u64) ((u32) b->a[i + 11])) * ((u64) ((u32) b->a[i + 12]))) << 1);
    b->a[i + 6] ^= b->a[i + 11];
    b->a[i + 6] = rotr64(b->a[i + 6], 24);
    b->a[i + 1] += b->a[i + 6] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 6]))) << 1);
    b->a[i + 12] ^= b->a[i + 1];
    b->a[i + 12] = rotr64(b->a[i + 12], 16);
    b->a[i + 11] += b->a[i + 12] + ((((u64) ((u32) b->a[i + 11])) * ((u64) ((u32) b->a[i + 12]))) << 1);
    b->a[i + 6] ^= b->a[i + 11];
    b->a[i + 6] = rotr64(b->a[i + 6], 63);
    b->a[i + 2] += b->a[i + 7] + ((((u64) ((u32) b->a[i + 2])) * ((u64) ((u32) b->a[i + 7]))) << 1);
    b->a[i + 13] ^= b->a[i + 2];
    b->a[i + 13] = rotr64(b->a[i + 13], 32);
    b->a[i + 8] += b->a[i + 13] + ((((u64) ((u32) b->a[i + 8])) * ((u64) ((u32) b->a[i + 13]))) << 1);
    b->a[i + 7] ^= b->a[i + 8];
    b->a[i + 7] = rotr64(b->a[i + 7], 24);
    b->a[i + 2] += b->a[i + 7] + ((((u64) ((u32) b->a[i + 2])) * ((u64) ((u32) b->a[i + 7]))) << 1);
    b->a[i + 13] ^= b->a[i + 2];
    b->a[i + 13] = rotr64(b->a[i + 13], 16);
    b->a[i + 8] += b->a[i + 13] + ((((u64) ((u32) b->a[i + 8])) * ((u64) ((u32) b->a[i + 13]))) << 1);
    b->a[i + 7] ^= b->a[i + 8];
    b->a[i + 7] = rotr64(b->a[i + 7], 63);
    b->a[i + 3] += b->a[i + 4] + ((((u64) ((u32) b->a[i + 3])) * ((u64) ((u32) b->a[i + 4]))) << 1);
    b->a[i + 14] ^= b->a[i + 3];
    b->a[i + 14] = rotr64(b->a[i + 14], 32);
    b->a[i + 9] += b->a[i + 14] + ((((u64) ((u32) b->a[i + 9])) * ((u64) ((u32) b->a[i + 14]))) << 1);
    b->a[i + 4] ^= b->a[i + 9];
    b->a[i + 4] = rotr64(b->a[i + 4], 24);
    b->a[i + 3] += b->a[i + 4] + ((((u64) ((u32) b->a[i + 3])) * ((u64) ((u32) b->a[i + 4]))) << 1);
    b->a[i + 14] ^= b->a[i + 3];
    b->a[i + 14] = rotr64(b->a[i + 14], 16);
    b->a[i + 9] += b->a[i + 14] + ((((u64) ((u32) b->a[i + 9])) * ((u64) ((u32) b->a[i + 14]))) << 1);
    b->a[i + 4] ^= b->a[i + 9];
    b->a[i + 4] = rotr64(b->a[i + 4], 63);
  }

  for (int i = 0; i < 16; i += 2)
  {
    b->a[i] += b->a[i + 32] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 32]))) << 1);
    b->a[i + 96] ^= b->a[i];
    b->a[i + 96] = rotr64(b->a[i + 96], 32);
    b->a[i + 64] += b->a[i + 96] + ((((u64) ((u32) b->a[i + 64])) * ((u64) ((u32) b->a[i + 96]))) << 1);
    b->a[i + 32] ^= b->a[i + 64];
    b->a[i + 32] = rotr64(b->a[i + 32], 24);
    b->a[i] += b->a[i + 32] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 32]))) << 1);
    b->a[i + 96] ^= b->a[i];
    b->a[i + 96] = rotr64(b->a[i + 96], 16);
    b->a[i + 64] += b->a[i + 96] + ((((u64) ((u32) b->a[i + 64])) * ((u64) ((u32) b->a[i + 96]))) << 1);
    b->a[i + 32] ^= b->a[i + 64];
    b->a[i + 32] = rotr64(b->a[i + 32], 63);
    b->a[i + 1] += b->a[i + 33] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 33]))) << 1);
    b->a[i + 97] ^= b->a[i + 1];
    b->a[i + 97] = rotr64(b->a[i + 97], 32);
    b->a[i + 65] += b->a[i + 97] + ((((u64) ((u32) b->a[i + 65])) * ((u64) ((u32) b->a[i + 97]))) << 1);
    b->a[i + 33] ^= b->a[i + 65];
    b->a[i + 33] = rotr64(b->a[i + 33], 24);
    b->a[i + 1] += b->a[i + 33] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 33]))) << 1);
    b->a[i + 97] ^= b->a[i + 1];
    b->a[i + 97] = rotr64(b->a[i + 97], 16);
    b->a[i + 65] += b->a[i + 97] + ((((u64) ((u32) b->a[i + 65])) * ((u64) ((u32) b->a[i + 97]))) << 1);
    b->a[i + 33] ^= b->a[i + 65];
    b->a[i + 33] = rotr64(b->a[i + 33], 63);
    b->a[i + 16] += b->a[i + 48] + ((((u64) ((u32) b->a[i + 16])) * ((u64) ((u32) b->a[i + 48]))) << 1);
    b->a[i + 112] ^= b->a[i + 16];
    b->a[i + 112] = rotr64(b->a[i + 112], 32);
    b->a[i + 80] += b->a[i + 112] + ((((u64) ((u32) b->a[i + 80])) * ((u64) ((u32) b->a[i + 112]))) << 1);
    b->a[i + 48] ^= b->a[i + 80];
    b->a[i + 48] = rotr64(b->a[i + 48], 24);
    b->a[i + 16] += b->a[i + 48] + ((((u64) ((u32) b->a[i + 16])) * ((u64) ((u32) b->a[i + 48]))) << 1);
    b->a[i + 112] ^= b->a[i + 16];
    b->a[i + 112] = rotr64(b->a[i + 112], 16);
    b->a[i + 80] += b->a[i + 112] + ((((u64) ((u32) b->a[i + 80])) * ((u64) ((u32) b->a[i + 112]))) << 1);
    b->a[i + 48] ^= b->a[i + 80];
    b->a[i + 48] = rotr64(b->a[i + 48], 63);
    b->a[i + 17] += b->a[i + 49] + ((((u64) ((u32) b->a[i + 17])) * ((u64) ((u32) b->a[i + 49]))) << 1);
    b->a[i + 113] ^= b->a[i + 17];
    b->a[i + 113] = rotr64(b->a[i + 113], 32);
    b->a[i + 81] += b->a[i + 113] + ((((u64) ((u32) b->a[i + 81])) * ((u64) ((u32) b->a[i + 113]))) << 1);
    b->a[i + 49] ^= b->a[i + 81];
    b->a[i + 49] = rotr64(b->a[i + 49], 24);
    b->a[i + 17] += b->a[i + 49] + ((((u64) ((u32) b->a[i + 17])) * ((u64) ((u32) b->a[i + 49]))) << 1);
    b->a[i + 113] ^= b->a[i + 17];
    b->a[i + 113] = rotr64(b->a[i + 113], 16);
    b->a[i + 81] += b->a[i + 113] + ((((u64) ((u32) b->a[i + 81])) * ((u64) ((u32) b->a[i + 113]))) << 1);
    b->a[i + 49] ^= b->a[i + 81];
    b->a[i + 49] = rotr64(b->a[i + 49], 63);
    b->a[i] += b->a[i + 33] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 33]))) << 1);
    b->a[i + 113] ^= b->a[i];
    b->a[i + 113] = rotr64(b->a[i + 113], 32);
    b->a[i + 80] += b->a[i + 113] + ((((u64) ((u32) b->a[i + 80])) * ((u64) ((u32) b->a[i + 113]))) << 1);
    b->a[i + 33] ^= b->a[i + 80];
    b->a[i + 33] = rotr64(b->a[i + 33], 24);
    b->a[i] += b->a[i + 33] + ((((u64) ((u32) b->a[i])) * ((u64) ((u32) b->a[i + 33]))) << 1);
    b->a[i + 113] ^= b->a[i];
    b->a[i + 113] = rotr64(b->a[i + 113], 16);
    b->a[i + 80] += b->a[i + 113] + ((((u64) ((u32) b->a[i + 80])) * ((u64) ((u32) b->a[i + 113]))) << 1);
    b->a[i + 33] ^= b->a[i + 80];
    b->a[i + 33] = rotr64(b->a[i + 33], 63);
    b->a[i + 1] += b->a[i + 48] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 48]))) << 1);
    b->a[i + 96] ^= b->a[i + 1];
    b->a[i + 96] = rotr64(b->a[i + 96], 32);
    b->a[i + 81] += b->a[i + 96] + ((((u64) ((u32) b->a[i + 81])) * ((u64) ((u32) b->a[i + 96]))) << 1);
    b->a[i + 48] ^= b->a[i + 81];
    b->a[i + 48] = rotr64(b->a[i + 48], 24);
    b->a[i + 1] += b->a[i + 48] + ((((u64) ((u32) b->a[i + 1])) * ((u64) ((u32) b->a[i + 48]))) << 1);
    b->a[i + 96] ^= b->a[i + 1];
    b->a[i + 96] = rotr64(b->a[i + 96], 16);
    b->a[i + 81] += b->a[i + 96] + ((((u64) ((u32) b->a[i + 81])) * ((u64) ((u32) b->a[i + 96]))) << 1);
    b->a[i + 48] ^= b->a[i + 81];
    b->a[i + 48] = rotr64(b->a[i + 48], 63);
    b->a[i + 16] += b->a[i + 49] + ((((u64) ((u32) b->a[i + 16])) * ((u64) ((u32) b->a[i + 49]))) << 1);
    b->a[i + 97] ^= b->a[i + 16];
    b->a[i + 97] = rotr64(b->a[i + 97], 32);
    b->a[i + 64] += b->a[i + 97] + ((((u64) ((u32) b->a[i + 64])) * ((u64) ((u32) b->a[i + 97]))) << 1);
    b->a[i + 49] ^= b->a[i + 64];
    b->a[i + 49] = rotr64(b->a[i + 49], 24);
    b->a[i + 16] += b->a[i + 49] + ((((u64) ((u32) b->a[i + 16])) * ((u64) ((u32) b->a[i + 49]))) << 1);
    b->a[i + 97] ^= b->a[i + 16];
    b->a[i + 97] = rotr64(b->a[i + 97], 16);
    b->a[i + 64] += b->a[i + 97] + ((((u64) ((u32) b->a[i + 64])) * ((u64) ((u32) b->a[i + 97]))) << 1);
    b->a[i + 49] ^= b->a[i + 64];
    b->a[i + 49] = rotr64(b->a[i + 49], 63);
    b->a[i + 17] += b->a[i + 32] + ((((u64) ((u32) b->a[i + 17])) * ((u64) ((u32) b->a[i + 32]))) << 1);
    b->a[i + 112] ^= b->a[i + 17];
    b->a[i + 112] = rotr64(b->a[i + 112], 32);
    b->a[i + 65] += b->a[i + 112] + ((((u64) ((u32) b->a[i + 65])) * ((u64) ((u32) b->a[i + 112]))) << 1);
    b->a[i + 32] ^= b->a[i + 65];
    b->a[i + 32] = rotr64(b->a[i + 32], 24);
    b->a[i + 17] += b->a[i + 32] + ((((u64) ((u32) b->a[i + 17])) * ((u64) ((u32) b->a[i + 32]))) << 1);
    b->a[i + 112] ^= b->a[i + 17];
    b->a[i + 112] = rotr64(b->a[i + 112], 16);
    b->a[i + 65] += b->a[i + 112] + ((((u64) ((u32) b->a[i + 65])) * ((u64) ((u32) b->a[i + 112]))) << 1);
    b->a[i + 32] ^= b->a[i + 65];
    b->a[i + 32] = rotr64(b->a[i + 32], 63);
  }

}

void crypto_argon2(u8 *hash, u32 hash_size, void *work_area, crypto_argon2_config config, crypto_argon2_inputs inputs, crypto_argon2_extras extras)
{
  const u32 segment_size = (config.nb_blocks / config.nb_lanes) / 4;
  const u32 lane_size = segment_size * 4;
  const u32 nb_blocks = lane_size * config.nb_lanes;
  blk *blocks = (blk *) work_area;
  {
    u8 initial_hash[72];
    crypto_blake2b_ctx ctx;
    crypto_blake2b_init(&ctx, 64);
    blake_update_32(&ctx, config.nb_lanes);
    blake_update_32(&ctx, hash_size);
    blake_update_32(&ctx, config.nb_blocks);
    blake_update_32(&ctx, config.nb_passes);
    blake_update_32(&ctx, 0x13);
    blake_update_32(&ctx, config.algorithm);
    blake_update_32_buf(&ctx, inputs.pass, inputs.pass_size);
    blake_update_32_buf(&ctx, inputs.salt, inputs.salt_size);
    blake_update_32_buf(&ctx, extras.key, extras.key_size);
    blake_update_32_buf(&ctx, extras.ad, extras.ad_size);
    crypto_blake2b_final(&ctx, initial_hash);
    u8 hash_area[1024];
    for (u32 l = 0; l < config.nb_lanes; l++)
    {
      for (u32 i = 0; i < 2; i++)
      {
        store32_le(initial_hash + 64, i);
        store32_le(initial_hash + 68, l);
        extended_hash(hash_area, 1024, initial_hash, 72);
        load64_le_buf(blocks[(l * lane_size) + i].a, hash_area, 128);
      }

    }

    crypto_wipe(initial_hash, sizeof(initial_hash));
    crypto_wipe(hash_area, sizeof(hash_area));
  }
  int constant_time = config.algorithm != 0;
  blk tmp;
  for (u32 pass = 0; pass < config.nb_passes; pass++)
  {
    for (u32 slice = 0; slice < 4; slice++)
    {
      u32 pass_offset = ((pass == 0) && (slice == 0)) ? (2) : (0);
      u32 slice_offset = slice * segment_size;
      if ((slice == 2) && (config.algorithm == 2))
      {
        constant_time = 0;
      }
      for (u32 segment = 0; segment < config.nb_lanes; segment++)
      {
        blk index_block;
        u32 index_ctr = 1;
        for (u32 block = pass_offset; block < segment_size; block++)
        {
          u32 lane_offset = segment * lane_size;
          blk *segment_start = (blocks + lane_offset) + slice_offset;
          blk *current = segment_start + block;
          blk *previous = ((block == 0) && (slice_offset == 0)) ? ((segment_start + lane_size) - 1) : ((segment_start + block) - 1);
          u64 index_seed;
          if (constant_time)
          {
            if ((block == pass_offset) || ((block % 128) == 0))
            {
              for (size_t _i_ = 0; _i_ < 128; _i_++)
                index_block.a[_i_] = 0;

              index_block.a[0] = pass;
              index_block.a[1] = segment;
              index_block.a[2] = slice;
              index_block.a[3] = nb_blocks;
              index_block.a[4] = config.nb_passes;
              index_block.a[5] = config.algorithm;
              index_block.a[6] = index_ctr;
              index_ctr++;
              copy_block(&tmp, &index_block);
              g_rounds(&index_block);
              xor_block(&index_block, &tmp);
              copy_block(&tmp, &index_block);
              g_rounds(&index_block);
              xor_block(&index_block, &tmp);
            }
            index_seed = index_block.a[block % 128];
          }
          else
          {
            index_seed = previous->a[0];
          }
          u32 next_slice = ((slice + 1) % 4) * segment_size;
          u32 window_start = (pass == 0) ? (0) : (next_slice);
          u32 nb_segments = (pass == 0) ? (slice) : (3);
          u64 lane = ((pass == 0) && (slice == 0)) ? (segment) : ((index_seed >> 32) % config.nb_lanes);
          u32 window_size = (nb_segments * segment_size) + ((lane == segment) ? (block - 1) : ((block == 0) ? ((u32) (-1)) : (0)));
          u64 j1 = index_seed & 0xffffffff;
          u64 x = (j1 * j1) >> 32;
          u64 y = (window_size * x) >> 32;
          u64 z = (window_size - 1) - y;
          u64 ref = (window_start + z) % lane_size;
          u32 index = (lane * lane_size) + ((u32) ref);
          blk *reference = blocks + index;
          copy_block(&tmp, previous);
          xor_block(&tmp, reference);
          if (pass == 0)
          {
            copy_block(current, &tmp);
          }
          else
          {
            xor_block(current, &tmp);
          }
          g_rounds(&tmp);
          xor_block(current, &tmp);
        }

      }

    }

  }

  volatile u64 *p = tmp.a;
  for (size_t _i_ = 0; _i_ < 128; _i_++)
    p[_i_] = 0;

  blk *last_block = (blocks + lane_size) - 1;
  for (u32 lane = 1; lane < config.nb_lanes; lane++)
  {
    blk *next_block = last_block + lane_size;
    xor_block(next_block, last_block);
    last_block = next_block;
  }

  u8 final_block[1024];
  store64_le_buf(final_block, last_block->a, 128);
  p = (u64 *) work_area;
  for (size_t _i_ = 0; _i_ < (128 * nb_blocks); _i_++)
    p[_i_] = 0;

  extended_hash(hash, hash_size, final_block, 1024);
  crypto_wipe(final_block, sizeof(final_block));
}

