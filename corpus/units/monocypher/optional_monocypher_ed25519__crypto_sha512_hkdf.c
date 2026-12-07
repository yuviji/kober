typedef unsigned long size_t;
typedef unsigned char uint8_t;
void crypto_sha512_hmac(uint8_t hmac[64], const uint8_t *key, size_t key_size, const uint8_t *message, size_t message_size);
void crypto_sha512_hkdf_expand(uint8_t *okm, size_t okm_size, const uint8_t *prk, size_t prk_size, const uint8_t *info, size_t info_size);
typedef uint8_t u8;
void crypto_sha512_hkdf(u8 *okm, size_t okm_size, const u8 *ikm, size_t ikm_size, const u8 *salt, size_t salt_size, const u8 *info, size_t info_size)
{
  u8 prk[64];
  crypto_sha512_hmac(prk, salt, salt_size, ikm, ikm_size);
  crypto_sha512_hkdf_expand(okm, okm_size, prk, sizeof(prk), info, info_size);
}

