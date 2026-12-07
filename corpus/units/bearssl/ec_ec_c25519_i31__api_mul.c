typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i31_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_decode_mod(uint32_t *x, const void *src, size_t len, const uint32_t *m);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i31_encode(void *dst, size_t len, const uint32_t *x);
void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
static const uint32_t C255_P[] = {0x00000107, 0x7FFFFFED, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x0000007F};
static const uint32_t C255_R2[] = {0x00000107, 0x00000000, 0x02D20000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
static const uint32_t C255_A24[] = {0x00000107, 0x53000000, 0x0000468B, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
static void cswap(uint32_t *a, uint32_t *b, uint32_t ctl)
{
  int i;
  ctl = -ctl;
  for (i = 0; i < 10; i++)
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

static void c255_add(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t ctl;
  uint32_t t[10];
  memcpy(t, a, sizeof(t));
  ctl = br_i31_add(t, b, 1);
  ctl |= NOT(br_i31_sub(t, C255_P, 0));
  br_i31_sub(t, C255_P, ctl);
  memcpy(d, t, sizeof(t));
}

static void c255_sub(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[10];
  memcpy(t, a, sizeof(t));
  br_i31_add(t, C255_P, br_i31_sub(t, b, 1));
  memcpy(d, t, sizeof(t));
}

static void c255_mul(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[10];
  br_i31_montymul(t, a, b, C255_P, 0x286BCA1B);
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
  uint32_t x1[10];
  uint32_t x2[10];
  uint32_t x3[10];
  uint32_t z2[10];
  uint32_t z3[10];
  uint32_t a[10];
  uint32_t aa[10];
  uint32_t b[10];
  uint32_t bb[10];
  uint32_t c[10];
  uint32_t d[10];
  uint32_t e[10];
  uint32_t da[10];
  uint32_t cb[10];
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
  br_i31_zero(b, 0x108);
  b[9] = 0x0100;
  br_i31_decode_mod(a, G, 32, b);
  a[0] = 0x107;
  br_i31_sub(a, C255_P, NOT(br_i31_sub(a, C255_P, 0)));
  br_i31_montymul(x1, a, C255_R2, C255_P, 0x286BCA1B);
  memcpy(x3, x1, sizeof(x1));
  br_i31_zero(z2, C255_P[0]);
  memcpy(x2, z2, sizeof(z2));
  x2[1] = 0x13000000;
  memcpy(z3, x2, sizeof(x2));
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
  memcpy(a, z2, sizeof(z2));
  for (i = 0; i < 15; i++)
  {
    c255_mul(a, a, a);
    c255_mul(a, a, z2);
  }

  memcpy(b, a, sizeof(a));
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
  br_i31_zero(a, C255_P[0]);
  a[1] = 1;
  br_i31_montymul(x2, a, b, C255_P, 0x286BCA1B);
  br_i31_encode(G, 32, x2);
  byteswap(G);
  return 1;
}

