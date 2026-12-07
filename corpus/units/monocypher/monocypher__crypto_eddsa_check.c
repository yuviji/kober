typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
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
void crypto_eddsa_reduce(uint8_t reduced[32], const uint8_t expanded[64]);
int crypto_eddsa_check_equation(const uint8_t signature[64], const uint8_t public_key[32], const uint8_t h_ram[32]);
typedef uint8_t u8;
static void hash_reduce(u8 h[32], const u8 *a, size_t a_size, const u8 *b, size_t b_size, const u8 *c, size_t c_size)
{
  u8 hash[64];
  crypto_blake2b_ctx ctx;
  crypto_blake2b_init(&ctx, 64);
  crypto_blake2b_update(&ctx, a, a_size);
  crypto_blake2b_update(&ctx, b, b_size);
  crypto_blake2b_update(&ctx, c, c_size);
  crypto_blake2b_final(&ctx, hash);
  crypto_eddsa_reduce(h, hash);
}

int crypto_eddsa_check(const u8 signature[64], const u8 public_key[32], const u8 *message, size_t message_size)
{
  u8 h[32];
  hash_reduce(h, signature, 32, public_key, 32, message, message_size);
  return crypto_eddsa_check_equation(signature, public_key, h);
}

