typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
static uint32_t le8_to_le30(uint32_t *dst, const unsigned char *src, size_t len)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    uint32_t b;
    b = *(src++);
    if (acc_len < 22)
    {
      acc |= b << acc_len;
      acc_len += 8;
    }
    else
    {
      *(dst++) = (acc | (b << acc_len)) & 0x3FFFFFFF;
      acc = b >> (30 - acc_len);
      acc_len -= 22;
    }
  }

  return acc;
}

static void le30_to_le8(unsigned char *dst, size_t len, const uint32_t *src)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    if (acc_len < 8)
    {
      uint32_t w;
      w = *(src++);
      *(dst++) = (unsigned char) (acc | (w << acc_len));
      acc = w >> (8 - acc_len);
      acc_len += 22;
    }
    else
    {
      *(dst++) = (unsigned char) acc;
      acc >>= 8;
      acc_len -= 8;
    }
  }

}

static void mul9(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint64_t t[17];
  uint64_t cc;
  int i;
  t[0] = ((uint64_t) a[0]) * ((uint64_t) b[0]);
  t[1] = (((uint64_t) a[0]) * ((uint64_t) b[1])) + (((uint64_t) a[1]) * ((uint64_t) b[0]));
  t[2] = ((((uint64_t) a[0]) * ((uint64_t) b[2])) + (((uint64_t) a[1]) * ((uint64_t) b[1]))) + (((uint64_t) a[2]) * ((uint64_t) b[0]));
  t[3] = (((((uint64_t) a[0]) * ((uint64_t) b[3])) + (((uint64_t) a[1]) * ((uint64_t) b[2]))) + (((uint64_t) a[2]) * ((uint64_t) b[1]))) + (((uint64_t) a[3]) * ((uint64_t) b[0]));
  t[4] = ((((((uint64_t) a[0]) * ((uint64_t) b[4])) + (((uint64_t) a[1]) * ((uint64_t) b[3]))) + (((uint64_t) a[2]) * ((uint64_t) b[2]))) + (((uint64_t) a[3]) * ((uint64_t) b[1]))) + (((uint64_t) a[4]) * ((uint64_t) b[0]));
  t[5] = (((((((uint64_t) a[0]) * ((uint64_t) b[5])) + (((uint64_t) a[1]) * ((uint64_t) b[4]))) + (((uint64_t) a[2]) * ((uint64_t) b[3]))) + (((uint64_t) a[3]) * ((uint64_t) b[2]))) + (((uint64_t) a[4]) * ((uint64_t) b[1]))) + (((uint64_t) a[5]) * ((uint64_t) b[0]));
  t[6] = ((((((((uint64_t) a[0]) * ((uint64_t) b[6])) + (((uint64_t) a[1]) * ((uint64_t) b[5]))) + (((uint64_t) a[2]) * ((uint64_t) b[4]))) + (((uint64_t) a[3]) * ((uint64_t) b[3]))) + (((uint64_t) a[4]) * ((uint64_t) b[2]))) + (((uint64_t) a[5]) * ((uint64_t) b[1]))) + (((uint64_t) a[6]) * ((uint64_t) b[0]));
  t[7] = (((((((((uint64_t) a[0]) * ((uint64_t) b[7])) + (((uint64_t) a[1]) * ((uint64_t) b[6]))) + (((uint64_t) a[2]) * ((uint64_t) b[5]))) + (((uint64_t) a[3]) * ((uint64_t) b[4]))) + (((uint64_t) a[4]) * ((uint64_t) b[3]))) + (((uint64_t) a[5]) * ((uint64_t) b[2]))) + (((uint64_t) a[6]) * ((uint64_t) b[1]))) + (((uint64_t) a[7]) * ((uint64_t) b[0]));
  t[8] = ((((((((((uint64_t) a[0]) * ((uint64_t) b[8])) + (((uint64_t) a[1]) * ((uint64_t) b[7]))) + (((uint64_t) a[2]) * ((uint64_t) b[6]))) + (((uint64_t) a[3]) * ((uint64_t) b[5]))) + (((uint64_t) a[4]) * ((uint64_t) b[4]))) + (((uint64_t) a[5]) * ((uint64_t) b[3]))) + (((uint64_t) a[6]) * ((uint64_t) b[2]))) + (((uint64_t) a[7]) * ((uint64_t) b[1]))) + (((uint64_t) a[8]) * ((uint64_t) b[0]));
  t[9] = (((((((((uint64_t) a[1]) * ((uint64_t) b[8])) + (((uint64_t) a[2]) * ((uint64_t) b[7]))) + (((uint64_t) a[3]) * ((uint64_t) b[6]))) + (((uint64_t) a[4]) * ((uint64_t) b[5]))) + (((uint64_t) a[5]) * ((uint64_t) b[4]))) + (((uint64_t) a[6]) * ((uint64_t) b[3]))) + (((uint64_t) a[7]) * ((uint64_t) b[2]))) + (((uint64_t) a[8]) * ((uint64_t) b[1]));
  t[10] = ((((((((uint64_t) a[2]) * ((uint64_t) b[8])) + (((uint64_t) a[3]) * ((uint64_t) b[7]))) + (((uint64_t) a[4]) * ((uint64_t) b[6]))) + (((uint64_t) a[5]) * ((uint64_t) b[5]))) + (((uint64_t) a[6]) * ((uint64_t) b[4]))) + (((uint64_t) a[7]) * ((uint64_t) b[3]))) + (((uint64_t) a[8]) * ((uint64_t) b[2]));
  t[11] = (((((((uint64_t) a[3]) * ((uint64_t) b[8])) + (((uint64_t) a[4]) * ((uint64_t) b[7]))) + (((uint64_t) a[5]) * ((uint64_t) b[6]))) + (((uint64_t) a[6]) * ((uint64_t) b[5]))) + (((uint64_t) a[7]) * ((uint64_t) b[4]))) + (((uint64_t) a[8]) * ((uint64_t) b[3]));
  t[12] = ((((((uint64_t) a[4]) * ((uint64_t) b[8])) + (((uint64_t) a[5]) * ((uint64_t) b[7]))) + (((uint64_t) a[6]) * ((uint64_t) b[6]))) + (((uint64_t) a[7]) * ((uint64_t) b[5]))) + (((uint64_t) a[8]) * ((uint64_t) b[4]));
  t[13] = (((((uint64_t) a[5]) * ((uint64_t) b[8])) + (((uint64_t) a[6]) * ((uint64_t) b[7]))) + (((uint64_t) a[7]) * ((uint64_t) b[6]))) + (((uint64_t) a[8]) * ((uint64_t) b[5]));
  t[14] = ((((uint64_t) a[6]) * ((uint64_t) b[8])) + (((uint64_t) a[7]) * ((uint64_t) b[7]))) + (((uint64_t) a[8]) * ((uint64_t) b[6]));
  t[15] = (((uint64_t) a[7]) * ((uint64_t) b[8])) + (((uint64_t) a[8]) * ((uint64_t) b[7]));
  t[16] = ((uint64_t) a[8]) * ((uint64_t) b[8]);
  cc = 0;
  for (i = 0; i < 17; i++)
  {
    uint64_t w;
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  d[17] = (uint32_t) cc;
}

static void square9(uint32_t *d, const uint32_t *a)
{
  uint64_t t[17];
  uint64_t cc;
  int i;
  t[0] = ((uint64_t) a[0]) * ((uint64_t) a[0]);
  t[1] = (((uint64_t) a[0]) * ((uint64_t) a[1])) << 1;
  t[2] = (((uint64_t) a[1]) * ((uint64_t) a[1])) + ((((uint64_t) a[0]) * ((uint64_t) a[2])) << 1);
  t[3] = ((((uint64_t) a[0]) * ((uint64_t) a[3])) + (((uint64_t) a[1]) * ((uint64_t) a[2]))) << 1;
  t[4] = (((uint64_t) a[2]) * ((uint64_t) a[2])) + (((((uint64_t) a[0]) * ((uint64_t) a[4])) + (((uint64_t) a[1]) * ((uint64_t) a[3]))) << 1);
  t[5] = (((((uint64_t) a[0]) * ((uint64_t) a[5])) + (((uint64_t) a[1]) * ((uint64_t) a[4]))) + (((uint64_t) a[2]) * ((uint64_t) a[3]))) << 1;
  t[6] = (((uint64_t) a[3]) * ((uint64_t) a[3])) + ((((((uint64_t) a[0]) * ((uint64_t) a[6])) + (((uint64_t) a[1]) * ((uint64_t) a[5]))) + (((uint64_t) a[2]) * ((uint64_t) a[4]))) << 1);
  t[7] = ((((((uint64_t) a[0]) * ((uint64_t) a[7])) + (((uint64_t) a[1]) * ((uint64_t) a[6]))) + (((uint64_t) a[2]) * ((uint64_t) a[5]))) + (((uint64_t) a[3]) * ((uint64_t) a[4]))) << 1;
  t[8] = (((uint64_t) a[4]) * ((uint64_t) a[4])) + (((((((uint64_t) a[0]) * ((uint64_t) a[8])) + (((uint64_t) a[1]) * ((uint64_t) a[7]))) + (((uint64_t) a[2]) * ((uint64_t) a[6]))) + (((uint64_t) a[3]) * ((uint64_t) a[5]))) << 1);
  t[9] = ((((((uint64_t) a[1]) * ((uint64_t) a[8])) + (((uint64_t) a[2]) * ((uint64_t) a[7]))) + (((uint64_t) a[3]) * ((uint64_t) a[6]))) + (((uint64_t) a[4]) * ((uint64_t) a[5]))) << 1;
  t[10] = (((uint64_t) a[5]) * ((uint64_t) a[5])) + ((((((uint64_t) a[2]) * ((uint64_t) a[8])) + (((uint64_t) a[3]) * ((uint64_t) a[7]))) + (((uint64_t) a[4]) * ((uint64_t) a[6]))) << 1);
  t[11] = (((((uint64_t) a[3]) * ((uint64_t) a[8])) + (((uint64_t) a[4]) * ((uint64_t) a[7]))) + (((uint64_t) a[5]) * ((uint64_t) a[6]))) << 1;
  t[12] = (((uint64_t) a[6]) * ((uint64_t) a[6])) + (((((uint64_t) a[4]) * ((uint64_t) a[8])) + (((uint64_t) a[5]) * ((uint64_t) a[7]))) << 1);
  t[13] = ((((uint64_t) a[5]) * ((uint64_t) a[8])) + (((uint64_t) a[6]) * ((uint64_t) a[7]))) << 1;
  t[14] = (((uint64_t) a[7]) * ((uint64_t) a[7])) + ((((uint64_t) a[6]) * ((uint64_t) a[8])) << 1);
  t[15] = (((uint64_t) a[7]) * ((uint64_t) a[8])) << 1;
  t[16] = ((uint64_t) a[8]) * ((uint64_t) a[8]);
  cc = 0;
  for (i = 0; i < 17; i++)
  {
    uint64_t w;
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  d[17] = (uint32_t) cc;
}

static uint32_t reduce_final_f255(uint32_t *d)
{
  uint32_t t[9];
  uint32_t cc;
  int i;
  memcpy(t, d, sizeof(t));
  cc = 19;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = t[i] + cc;
    cc = w >> 30;
    t[i] = w & 0x3FFFFFFF;
  }

  cc = t[8] >> 15;
  t[8] &= 0x7FFF;
  br_ccopy(cc, d, t, sizeof(t));
  return cc;
}

static void f255_mul(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[18];
  uint64_t cc;
  uint64_t w;
  int i;
  mul9(t, a, b);
  cc = ((uint64_t) (t[8] >> 15)) * ((uint64_t) 19);
  t[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = (((uint64_t) t[i]) + cc) + (((uint64_t) t[i + 9]) * ((uint64_t) 622592));
    t[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint64_t) (w >> 15)) * ((uint64_t) 19);
  t[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

static void f255_square(uint32_t *d, const uint32_t *a)
{
  uint32_t t[18];
  uint64_t cc;
  uint64_t w;
  int i;
  square9(t, a);
  cc = ((uint64_t) (t[8] >> 15)) * ((uint64_t) 19);
  t[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = (((uint64_t) t[i]) + cc) + (((uint64_t) t[i + 9]) * ((uint64_t) 622592));
    t[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint64_t) (w >> 15)) * ((uint64_t) 19);
  t[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

static void f255_add(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  int i;
  uint32_t cc;
  uint32_t w;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    w = (a[i] + b[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint32_t) (w >> 15)) * ((uint32_t) 19);
  d[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

static void f255_sub(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  int i;
  uint32_t cc;
  uint32_t w;
  cc = (uint32_t) (-38);
  for (i = 0; i < 9; i++)
  {
    w = (a[i] - b[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = (*((int32_t *) (&w))) >> 30;
  }

  cc = ((uint32_t) ((w + 0x10000) >> 15)) * ((uint32_t) 19);
  d[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

static void f255_mul_a24(uint32_t *d, const uint32_t *a)
{
  int i;
  uint64_t cc;
  uint64_t w;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    w = (((uint64_t) a[i]) * ((uint64_t) 121665)) + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint64_t) ((uint32_t) (w >> 15))) * ((uint64_t) 19);
  d[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = ((uint64_t) d[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

static void cswap(uint32_t *a, uint32_t *b, uint32_t ctl)
{
  int i;
  ctl = -ctl;
  for (i = 0; i < 9; i++)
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

uint32_t api_mul(unsigned char *G, size_t Glen, const unsigned char *kb, size_t kblen, int curve)
{
  uint32_t x1[9];
  uint32_t x2[9];
  uint32_t x3[9];
  uint32_t z2[9];
  uint32_t z3[9];
  uint32_t a[9];
  uint32_t aa[9];
  uint32_t b[9];
  uint32_t bb[9];
  uint32_t c[9];
  uint32_t d[9];
  uint32_t e[9];
  uint32_t da[9];
  uint32_t cb[9];
  unsigned char k[32];
  uint32_t swap;
  int i;
  (void) curve;
  if ((Glen != 32) || (kblen > 32))
  {
    return 0;
  }
  G[31] &= 0x7F;
  x1[8] = le8_to_le30(x1, G, 32);
  memcpy(x3, x1, sizeof(x1));
  memset(z2, 0, sizeof(z2));
  memset(x2, 0, sizeof(x2));
  x2[0] = 1;
  memset(z3, 0, sizeof(z3));
  z3[0] = 1;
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
    f255_add(a, x2, z2);
    f255_square(aa, a);
    f255_sub(b, x2, z2);
    f255_square(bb, b);
    f255_sub(e, aa, bb);
    f255_add(c, x3, z3);
    f255_sub(d, x3, z3);
    f255_mul(da, d, a);
    f255_mul(cb, c, b);
    f255_add(x3, da, cb);
    f255_square(x3, x3);
    f255_sub(z3, da, cb);
    f255_square(z3, z3);
    f255_mul(z3, z3, x1);
    f255_mul(x2, aa, bb);
    f255_mul_a24(z2, e);
    f255_add(z2, z2, aa);
    f255_mul(z2, e, z2);
  }

  cswap(x2, x3, swap);
  cswap(z2, z3, swap);
  memcpy(a, z2, sizeof(z2));
  for (i = 0; i < 15; i++)
  {
    f255_square(a, a);
    f255_mul(a, a, z2);
  }

  memcpy(b, a, sizeof(a));
  for (i = 0; i < 14; i++)
  {
    int j;
    for (j = 0; j < 16; j++)
    {
      f255_square(b, b);
    }

    f255_mul(b, b, a);
  }

  for (i = 14; i >= 0; i--)
  {
    f255_square(b, b);
    if ((0xFFEB >> i) & 1)
    {
      f255_mul(b, z2, b);
    }
  }

  f255_mul(x2, x2, b);
  reduce_final_f255(x2);
  le30_to_le8(G, 32, x2);
  return 1;
}

