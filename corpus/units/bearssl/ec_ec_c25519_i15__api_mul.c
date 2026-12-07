typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_encode(void *dst, size_t len, const uint16_t *x);
uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m);
static const uint16_t C255_P[] = {0x0110, 0x7FED, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF};
static const uint16_t C255_R2[] = {0x0110, 0x0169, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
static const uint16_t C255_A24[] = {0x0110, 0x45D3, 0x0046, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
static void cswap(uint16_t *a, uint16_t *b, uint32_t ctl)
{
  int i;
  ctl = -ctl;
  for (i = 0; i < 18; i++)
  {
    uint32_t aw;
    uint32_t bw;
    uint32_t tw;
    aw = a[i];
    bw = b[i];
    tw = ctl & (aw ^ bw);
    a[i] = aw ^ tw;
    b[i] = bw ^ tw;
  }

}

static void c255_add(uint16_t *d, const uint16_t *a, const uint16_t *b)
{
  uint32_t ctl;
  uint16_t t[18];
  memcpy(t, a, sizeof(t));
  ctl = br_i15_add(t, b, 1);
  ctl |= NOT(br_i15_sub(t, C255_P, 0));
  br_i15_sub(t, C255_P, ctl);
  memcpy(d, t, sizeof(t));
}

static void c255_sub(uint16_t *d, const uint16_t *a, const uint16_t *b)
{
  uint16_t t[18];
  memcpy(t, a, sizeof(t));
  br_i15_add(t, C255_P, br_i15_sub(t, b, 1));
  memcpy(d, t, sizeof(t));
}

static void c255_mul(uint16_t *d, const uint16_t *a, const uint16_t *b)
{
  uint16_t t[18];
  br_i15_montymul(t, a, b, C255_P, 0x4A1B);
  memcpy(d, t, sizeof(t));
}

static void byteswap(unsigned char *G)
{
  int i;
  for (i = 0; i < 16; i++)
  {
    unsigned char t;
    t = G[i];
    G[i] = G[31 - i];
    G[31 - i] = t;
  }

}

uint32_t api_mul(unsigned char *G, size_t Glen, const unsigned char *kb, size_t kblen, int curve)
{
  uint16_t x1[18];
  uint16_t x2[18];
  uint16_t x3[18];
  uint16_t z2[18];
  uint16_t z3[18];
  uint16_t a[19];
  uint16_t aa[18];
  uint16_t b[19];
  uint16_t bb[18];
  uint16_t c[18];
  uint16_t d[18];
  uint16_t e[18];
  uint16_t da[18];
  uint16_t cb[18];
  unsigned char k[32];
  uint32_t swap;
  int i;
  (void) curve;
  if ((Glen != 32) || (kblen > 32))
  {
    return 0;
  }
  G[31] &= 0x7F;
  byteswap(G);
  br_i15_zero(b, 0x111);
  b[18] = 1;
  br_i15_decode_mod(a, G, 32, b);
  a[0] = 0x110;
  br_i15_sub(a, C255_P, NOT(br_i15_sub(a, C255_P, 0)));
  br_i15_montymul(x1, a, C255_R2, C255_P, 0x4A1B);
  memcpy(x3, x1, 18 * (sizeof(uint16_t)));
  br_i15_zero(z2, C255_P[0]);
  memcpy(x2, z2, 18 * (sizeof(uint16_t)));
  x2[1] = 19;
  memcpy(z3, x2, 18 * (sizeof(uint16_t)));
  memcpy(k, kb, kblen);
  memset(k + kblen, 0, (sizeof(k)) - kblen);
  k[0] &= 0xF8;
  k[31] &= 0x7F;
  k[31] |= 0x40;
  swap = 0;
  for (i = 254; i >= 0; i--)
  {
    uint32_t kt;
    kt = (k[i >> 3] >> (i & 7)) & 1;
    swap ^= kt;
    cswap(x2, x3, swap);
    cswap(z2, z3, swap);
    swap = kt;
    c255_add(a, x2, z2);
    c255_mul(aa, a, a);
    c255_sub(b, x2, z2);
    c255_mul(bb, b, b);
    c255_sub(e, aa, bb);
    c255_add(c, x3, z3);
    c255_sub(d, x3, z3);
    c255_mul(da, d, a);
    c255_mul(cb, c, b);
    c255_add(x3, da, cb);
    c255_mul(x3, x3, x3);
    c255_sub(z3, da, cb);
    c255_mul(z3, z3, z3);
    c255_mul(z3, z3, x1);
    c255_mul(x2, aa, bb);
    c255_mul(z2, C255_A24, e);
    c255_add(z2, z2, aa);
    c255_mul(z2, e, z2);
  }

  cswap(x2, x3, swap);
  cswap(z2, z3, swap);
  memcpy(a, z2, 18 * (sizeof(uint16_t)));
  for (i = 0; i < 15; i++)
  {
    c255_mul(a, a, a);
    c255_mul(a, a, z2);
  }

  memcpy(b, a, 18 * (sizeof(uint16_t)));
  for (i = 0; i < 14; i++)
  {
    int j;
    for (j = 0; j < 16; j++)
    {
      c255_mul(b, b, b);
    }

    c255_mul(b, b, a);
  }

  for (i = 14; i >= 0; i--)
  {
    c255_mul(b, b, b);
    if ((0xFFEB >> i) & 1)
    {
      c255_mul(b, z2, b);
    }
  }

  c255_mul(b, x2, b);
  br_i15_zero(a, C255_P[0]);
  a[1] = 1;
  br_i15_montymul(x2, a, b, C255_P, 0x4A1B);
  br_i15_encode(G, 32, x2);
  byteswap(G);
  return 1;
}

