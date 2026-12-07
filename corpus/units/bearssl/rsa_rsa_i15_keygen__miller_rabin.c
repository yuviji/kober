typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef struct br_prng_class_ br_prng_class;
struct br_prng_class_
{
  size_t context_size;
  void (*init)(const br_prng_class **ctx, const void *params, const void *seed, size_t seed_len);
  void (*generate)(const br_prng_class **ctx, void *out, size_t len);
  void (*update)(const br_prng_class **ctx, const void *seed, size_t seed_len);
};
inline static uint32_t EQ0(int32_t x)
{
  uint32_t q;
  q = (uint32_t) x;
  return (~(q | (-q))) >> 31;
}

uint16_t br_i15_ninv15(uint16_t x);
uint32_t br_i15_modpow_opt(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *tmp, size_t twlen);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
static void mkrand(const br_prng_class **rng, uint16_t *x, uint32_t esize)
{
  size_t u;
  size_t len;
  unsigned int m;
  len = (esize + 15) >> 4;
  (*rng)->generate(rng, x + 1, len * (sizeof(uint16_t)));
  for (u = 1; u < len; u++)
  {
    x[u] &= 0x7FFF;
  }

  m = esize & 15;
  if (m == 0)
  {
    x[len] &= 0x7FFF;
  }
  else
  {
    x[len] &= 0x7FFF >> (15 - m);
  }
}

uint32_t miller_rabin(const br_prng_class **rng, const uint16_t *x, int n, uint16_t *t, size_t tlen)
{
  unsigned char *xm1d2;
  size_t xlen;
  size_t xm1d2_len;
  size_t xm1d2_len_u16;
  size_t u;
  uint32_t asize;
  unsigned int cc;
  uint16_t x0i;
  xm1d2 = (unsigned char *) t;
  xm1d2_len = ((x[0] - (x[0] >> 4)) + 7) >> 3;
  br_i15_encode(xm1d2, xm1d2_len, x);
  cc = 0;
  for (u = 0; u < xm1d2_len; u++)
  {
    unsigned int w;
    w = xm1d2[u];
    xm1d2[u] = (unsigned char) ((w >> 1) | cc);
    cc = w << 7;
  }

  xm1d2_len_u16 = (xm1d2_len + 1) >> 1;
  t += xm1d2_len_u16;
  tlen -= xm1d2_len_u16;
  xlen = (x[0] + 15) >> 4;
  asize = (x[0] - 1) - EQ0(x[0] & 15);
  x0i = br_i15_ninv15(x[1]);
  while ((n--) > 0)
  {
    uint16_t *a;
    uint32_t eq1;
    uint32_t eqm1;
    a = t;
    a[0] = x[0];
    a[xlen] = 0;
    mkrand(rng, a, asize);
    br_i15_modpow_opt(a, xm1d2, xm1d2_len, x, x0i, (t + 1) + xlen, (tlen - 1) - xlen);
    eq1 = a[1] ^ 1;
    eqm1 = a[1] ^ (x[1] - 1);
    for (u = 2; u <= xlen; u++)
    {
      eq1 |= a[u];
      eqm1 |= a[u] ^ x[u];
    }

    if ((EQ0(eq1) | EQ0(eqm1)) == 0)
    {
      return 0;
    }
  }

  return 1;
}

