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
void crypto_blake2b_keyed_init(crypto_blake2b_ctx *ctx, size_t hash_size, const uint8_t *key, size_t key_size);
void crypto_blake2b_update(crypto_blake2b_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_blake2b_final(crypto_blake2b_ctx *ctx, uint8_t *hash);
typedef uint8_t u8;
void crypto_blake2b_keyed(u8 *hash, size_t hash_size, const u8 *key, size_t key_size, const u8 *message, size_t message_size)
{
  crypto_blake2b_ctx ctx;
  crypto_blake2b_keyed_init(&ctx, hash_size, key, key_size);
  crypto_blake2b_update(&ctx, message, message_size);
  crypto_blake2b_final(&ctx, hash);
}

