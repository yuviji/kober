typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef struct br_prng_class_ br_prng_class;
struct br_prng_class_
{
  size_t context_size;
  void (*init)(const br_prng_class **ctx, const void *params, const void *seed, size_t seed_len);
  void (*generate)(const br_prng_class **ctx, void *out, size_t len);
  void (*update)(const br_prng_class **ctx, const void *seed, size_t seed_len);
};
void mkrand(const br_prng_class **rng, uint32_t *x, uint32_t esize)
{
  size_t u;
  size_t len;
  unsigned int m;
  len = (esize + 31) >> 5;
  (*rng)->generate(rng, x + 1, len * (sizeof(uint32_t)));
  for (u = 1; u < len; u++)
  {
    x[u] &= 0x7FFFFFFF;
  }

  m = esize & 31;
  if (m == 0)
  {
    x[len] &= 0x7FFFFFFF;
  }
  else
  {
    x[len] &= 0x7FFFFFFF >> (31 - m);
  }
}

