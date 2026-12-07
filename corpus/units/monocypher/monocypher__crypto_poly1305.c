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
void crypto_poly1305_init(crypto_poly1305_ctx *ctx, const uint8_t key[32]);
void crypto_poly1305_update(crypto_poly1305_ctx *ctx, const uint8_t *message, size_t message_size);
void crypto_poly1305_final(crypto_poly1305_ctx *ctx, uint8_t mac[16]);
typedef uint8_t u8;
void crypto_poly1305(u8 mac[16], const u8 *message, size_t message_size, const u8 key[32])
{
  crypto_poly1305_ctx ctx;
  crypto_poly1305_init(&ctx, key);
  crypto_poly1305_update(&ctx, message, message_size);
  crypto_poly1305_final(&ctx, mac);
}

