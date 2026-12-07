typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct 
{
  uint32_t supported_curves;
  const unsigned char *(*generator)(int curve, size_t *len);
  const unsigned char *(*order)(int curve, size_t *len);
  size_t (*xoff)(int curve, size_t *len);
  uint32_t (*mul)(unsigned char *G, size_t Glen, const unsigned char *x, size_t xlen, int curve);
  size_t (*mulgen)(unsigned char *R, const unsigned char *x, size_t xlen, int curve);
  uint32_t (*muladd)(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve);
} br_ec_impl;
extern const br_ec_impl br_ec_prime_i15;
extern const br_ec_impl br_ec_p256_m15;
extern const br_ec_impl br_ec_c25519_m15;
uint32_t api_muladd(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve)
{
  switch (curve)
  {
    case 23:
      return br_ec_p256_m15.muladd(A, B, len, x, xlen, y, ylen, curve);

    case 29:
      return br_ec_c25519_m15.muladd(A, B, len, x, xlen, y, ylen, curve);

    default:
      return br_ec_prime_i15.muladd(A, B, len, x, xlen, y, ylen, curve);

  }

}

