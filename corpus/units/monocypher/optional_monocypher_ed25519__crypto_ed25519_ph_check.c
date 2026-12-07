typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
void crypto_eddsa_reduce(uint8_t reduced[32], const uint8_t expanded[64]);
int crypto_eddsa_check_equation(const uint8_t signature[64], const uint8_t public_key[32], const uint8_t h_ram[32]);
typedef struct 
{
  uint64_t hash[8];
  uint64_t input[16];
  uint64_t input_size[2];
  size_t input_idx;
} crypto_sha512_ctx;
void crypto_sha512_init(crypto_sha512_ctx *ctx);
void crypto_sha512_update(crypto_sha512_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_sha512_final(crypto_sha512_ctx *ctx, uint8_t hash[64]);
typedef uint8_t u8;
static void hash_reduce(u8 h[32], const u8 *a, size_t a_size, const u8 *b, size_t b_size, const u8 *c, size_t c_size, const u8 *d, size_t d_size)
{
  u8 hash[64];
  crypto_sha512_ctx ctx;
  crypto_sha512_init(&ctx);
  crypto_sha512_update(&ctx, a, a_size);
  crypto_sha512_update(&ctx, b, b_size);
  crypto_sha512_update(&ctx, c, c_size);
  crypto_sha512_update(&ctx, d, d_size);
  crypto_sha512_final(&ctx, hash);
  crypto_eddsa_reduce(h, hash);
}

static const u8 domain[34] = "SigEd25519 no Ed25519 collisions\1";
int crypto_ed25519_ph_check(const uint8_t sig[64], const uint8_t pk[32], const uint8_t msg_hash[64])
{
  u8 h_ram[32];
  hash_reduce(h_ram, domain, sizeof(domain), sig, 32, pk, 32, msg_hash, 64);
  return crypto_eddsa_check_equation(sig, pk, h_ram);
}

