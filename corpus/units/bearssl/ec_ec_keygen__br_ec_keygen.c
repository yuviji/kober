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
typedef struct 
{
  int curve;
  unsigned char *x;
  size_t xlen;
} br_ec_private_key;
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
size_t br_ec_keygen(const br_prng_class **rng_ctx, const br_ec_impl *impl, br_ec_private_key *sk, void *kbuf, int curve)
{
  const unsigned char *order;
  unsigned char *buf;
  size_t len;
  unsigned int mask;
  if (((curve < 0) || (curve >= 32)) || (((impl->supported_curves >> curve) & 1) == 0))
  {
    return 0;
  }
  order = impl->order(curve, &len);
  while ((len > 0) && ((*order) == 0))
  {
    order++;
    len--;
  }

  if ((kbuf == ((void *) 0)) || (len == 0))
  {
    return len;
  }
  mask = order[0];
  mask |= mask >> 1;
  mask |= mask >> 2;
  mask |= mask >> 4;
  buf = kbuf;
  for (;;)
  {
    size_t u;
    unsigned int cc;
    unsigned int zz;
    (*rng_ctx)->generate(rng_ctx, buf, len);
    buf[0] &= mask;
    cc = 0;
    u = len;
    zz = 0;
    while ((u--) > 0)
    {
      cc = (((unsigned int) ((buf[u] - order[u]) - cc)) >> 8) & 1;
      zz |= buf[u];
    }

    if ((cc != 0) && (zz != 0))
    {
      break;
    }
  }

  if (sk != ((void *) 0))
  {
    sk->curve = curve;
    sk->x = buf;
    sk->xlen = len;
  }
  return len;
}

