typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
void crypto_x25519_dirty_fast(uint8_t pk[32], const uint8_t sk[32]);
uint64_t crypto_chacha20_djb(uint8_t *cipher_text, const uint8_t *plain_text, size_t text_size, const uint8_t key[32], const uint8_t nonce[8], uint64_t ctr);
int crypto_elligator_rev(uint8_t hidden[32], const uint8_t curve[32], uint8_t tweak);
typedef uint8_t u8;
typedef uint64_t u64;
static const u8 zero[128] = {0};
void crypto_elligator_key_pair(u8 hidden[32], u8 secret_key[32], u8 seed[32])
{
  u8 pk[32];
  u8 buf[64];
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    (buf + 32)[_i_] = seed[_i_];

  do
  {
    crypto_chacha20_djb(buf, 0, 64, buf + 32, zero, 0);
    crypto_x25519_dirty_fast(pk, buf);
  }
  while (crypto_elligator_rev(buf + 32, pk, buf[32]));
  crypto_wipe(seed, 32);
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    hidden[_i_] = (buf + 32)[_i_];

  for (size_t _i_ = 0; _i_ < 32; _i_++)
    secret_key[_i_] = buf[_i_];

  crypto_wipe(buf, sizeof(buf));
  crypto_wipe(pk, sizeof(pk));
}

