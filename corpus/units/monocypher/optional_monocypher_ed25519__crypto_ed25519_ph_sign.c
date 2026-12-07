typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
void crypto_eddsa_trim_scalar(uint8_t out[32], const uint8_t in[32]);
void crypto_eddsa_reduce(uint8_t reduced[32], const uint8_t expanded[64]);
void crypto_eddsa_mul_add(uint8_t r[32], const uint8_t a[32], const uint8_t b[32], const uint8_t c[32]);
void crypto_eddsa_scalarbase(uint8_t point[32], const uint8_t scalar[32]);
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
void crypto_sha512(uint8_t hash[64], const uint8_t *message, size_t message_size);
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

static void ed25519_dom_sign(u8 signature[64], const u8 secret_key[32], const u8 *dom, size_t dom_size, const u8 *message, size_t message_size)
{
  u8 a[64];
  u8 r[32];
  u8 h[32];
  u8 R[32];
  const u8 *pk = secret_key + 32;
  crypto_sha512(a, secret_key, 32);
  crypto_eddsa_trim_scalar(a, a);
  hash_reduce(r, dom, dom_size, a + 32, 32, message, message_size, 0, 0);
  crypto_eddsa_scalarbase(R, r);
  hash_reduce(h, dom, dom_size, R, 32, pk, 32, message, message_size);
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    signature[_i_] = R[_i_];

  crypto_eddsa_mul_add(signature + 32, h, a, r);
  crypto_wipe(a, sizeof(a));
  crypto_wipe(r, sizeof(r));
}

static const u8 domain[34] = "SigEd25519 no Ed25519 collisions\1";
void crypto_ed25519_ph_sign(uint8_t signature[64], const uint8_t secret_key[64], const uint8_t message_hash[64])
{
  ed25519_dom_sign(signature, secret_key, domain, sizeof(domain), message_hash, 64);
}

