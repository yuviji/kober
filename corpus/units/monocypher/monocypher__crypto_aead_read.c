typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
int crypto_verify16(const uint8_t a[16], const uint8_t b[16]);
void crypto_wipe(void *secret, size_t size);
typedef struct 
{
  uint64_t counter;
  uint8_t key[32];
  uint8_t nonce[8];
} crypto_aead_ctx;
uint64_t crypto_chacha20_djb(uint8_t *cipher_text, const uint8_t *plain_text, size_t text_size, const uint8_t key[32], const uint8_t nonce[8], uint64_t ctr);
typedef struct 
{
  uint8_t c[16];
  size_t c_idx;
  uint32_t r[4];
  uint32_t pad[4];
  uint32_t h[5];
} crypto_poly1305_ctx;
void crypto_poly1305_init(crypto_poly1305_ctx *ctx, const uint8_t key[32]);
void crypto_poly1305_update(crypto_poly1305_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_poly1305_final(crypto_poly1305_ctx *ctx, uint8_t mac[16]);
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
static const u8 zero[128] = {0};
static size_t gap(size_t x, size_t pow_2)
{
  return ((~x) + 1) & (pow_2 - 1);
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

static void lock_auth(u8 mac[16], const u8 auth_key[32], const u8 *ad, size_t ad_size, const u8 *cipher_text, size_t text_size)
{
  u8 sizes[16];
  store64_le(sizes + 0, ad_size);
  store64_le(sizes + 8, text_size);
  crypto_poly1305_ctx poly_ctx;
  crypto_poly1305_init(&poly_ctx, auth_key);
  crypto_poly1305_update(&poly_ctx, ad, ad_size);
  crypto_poly1305_update(&poly_ctx, zero, gap(ad_size, 16));
  crypto_poly1305_update(&poly_ctx, cipher_text, text_size);
  crypto_poly1305_update(&poly_ctx, zero, gap(text_size, 16));
  crypto_poly1305_update(&poly_ctx, sizes, 16);
  crypto_poly1305_final(&poly_ctx, mac);
}

int crypto_aead_read(crypto_aead_ctx *ctx, u8 *plain_text, const u8 mac[16], const u8 *ad, size_t ad_size, const u8 *cipher_text, size_t text_size)
{
  u8 auth_key[64];
  u8 real_mac[16];
  crypto_chacha20_djb(auth_key, 0, 64, ctx->key, ctx->nonce, ctx->counter);
  lock_auth(real_mac, auth_key, ad, ad_size, cipher_text, text_size);
  int mismatch = crypto_verify16(mac, real_mac);
  if (!mismatch)
  {
    crypto_chacha20_djb(plain_text, cipher_text, text_size, ctx->key, ctx->nonce, ctx->counter + 1);
    for (size_t _i_ = 0; _i_ < 32; _i_++)
      ctx->key[_i_] = (auth_key + 32)[_i_];

  }
  crypto_wipe(auth_key, sizeof(auth_key));
  crypto_wipe(real_mac, sizeof(real_mac));
  return mismatch;
}

