typedef unsigned long size_t;
typedef unsigned char uint8_t;
void crypto_wipe(void *secret, size_t size);
void crypto_blake2b(uint8_t *hash, size_t hash_size, const uint8_t *message, size_t message_size);
void crypto_eddsa_trim_scalar(uint8_t out[32], const uint8_t in[32]);
void crypto_eddsa_scalarbase(uint8_t point[32], const uint8_t scalar[32]);
typedef uint8_t u8;
void crypto_eddsa_key_pair(u8 secret_key[64], u8 public_key[32], u8 seed[32])
{
  u8 a[64];
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    a[_i_] = seed[_i_];

  crypto_wipe(seed, 32);
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    secret_key[_i_] = a[_i_];

  crypto_blake2b(a, 64, a, 32);
  crypto_eddsa_trim_scalar(a, a);
  crypto_eddsa_scalarbase(secret_key + 32, a);
  for (size_t _i_ = 0; _i_ < 32; _i_++)
    public_key[_i_] = (secret_key + 32)[_i_];

  crypto_wipe(a, sizeof(a));
}

