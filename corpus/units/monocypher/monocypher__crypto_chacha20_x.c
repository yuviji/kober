typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
void crypto_chacha20_h(uint8_t out[32], const uint8_t key[32], const uint8_t in[16]);
uint64_t crypto_chacha20_djb(uint8_t *cipher_text, const uint8_t *plain_text, size_t text_size, const uint8_t key[32], const uint8_t nonce[8], uint64_t ctr);
typedef uint8_t u8;
typedef uint64_t u64;
u64 crypto_chacha20_x(u8 *cipher_text, const u8 *plain_text, size_t text_size, const u8 key[32], const u8 nonce[24], u64 ctr)
{
  u8 sub_key[32];
  crypto_chacha20_h(sub_key, key, nonce);
  ctr = crypto_chacha20_djb(cipher_text, plain_text, text_size, sub_key, nonce + 16, ctr);
  crypto_wipe(sub_key, sizeof(sub_key));
  return ctr;
}

