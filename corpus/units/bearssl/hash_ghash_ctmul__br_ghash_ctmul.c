typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

inline static void bmul(uint32_t *hi, uint32_t *lo, uint32_t x, uint32_t y)
{
  uint32_t x0;
  uint32_t x1;
  uint32_t x2;
  uint32_t x3;
  uint32_t y0;
  uint32_t y1;
  uint32_t y2;
  uint32_t y3;
  uint64_t z0;
  uint64_t z1;
  uint64_t z2;
  uint64_t z3;
  uint64_t z;
  x0 = x & ((uint32_t) 0x11111111);
  x1 = x & ((uint32_t) 0x22222222);
  x2 = x & ((uint32_t) 0x44444444);
  x3 = x & ((uint32_t) 0x88888888);
  y0 = y & ((uint32_t) 0x11111111);
  y1 = y & ((uint32_t) 0x22222222);
  y2 = y & ((uint32_t) 0x44444444);
  y3 = y & ((uint32_t) 0x88888888);
  z0 = (((((uint64_t) x0) * ((uint64_t) y0)) ^ (((uint64_t) x1) * ((uint64_t) y3))) ^ (((uint64_t) x2) * ((uint64_t) y2))) ^ (((uint64_t) x3) * ((uint64_t) y1));
  z1 = (((((uint64_t) x0) * ((uint64_t) y1)) ^ (((uint64_t) x1) * ((uint64_t) y0))) ^ (((uint64_t) x2) * ((uint64_t) y3))) ^ (((uint64_t) x3) * ((uint64_t) y2));
  z2 = (((((uint64_t) x0) * ((uint64_t) y2)) ^ (((uint64_t) x1) * ((uint64_t) y1))) ^ (((uint64_t) x2) * ((uint64_t) y0))) ^ (((uint64_t) x3) * ((uint64_t) y3));
  z3 = (((((uint64_t) x0) * ((uint64_t) y3)) ^ (((uint64_t) x1) * ((uint64_t) y2))) ^ (((uint64_t) x2) * ((uint64_t) y1))) ^ (((uint64_t) x3) * ((uint64_t) y0));
  z0 &= (uint64_t) 0x1111111111111111;
  z1 &= (uint64_t) 0x2222222222222222;
  z2 &= (uint64_t) 0x4444444444444444;
  z3 &= (uint64_t) 0x8888888888888888;
  z = ((z0 | z1) | z2) | z3;
  *lo = (uint32_t) z;
  *hi = (uint32_t) (z >> 32);
}

void br_ghash_ctmul(void *y, const void *h, const void *data, size_t len)
{
  const unsigned char *buf;
  const unsigned char *hb;
  unsigned char *yb;
  uint32_t yw[4];
  uint32_t hw[4];
  buf = data;
  yb = y;
  hb = h;
  yw[3] = br_dec32be(yb);
  yw[2] = br_dec32be(yb + 4);
  yw[1] = br_dec32be(yb + 8);
  yw[0] = br_dec32be(yb + 12);
  hw[3] = br_dec32be(hb);
  hw[2] = br_dec32be(hb + 4);
  hw[1] = br_dec32be(hb + 8);
  hw[0] = br_dec32be(hb + 12);
  while (len > 0)
  {
    const unsigned char *src;
    unsigned char tmp[16];
    int i;
    uint32_t a[9];
    uint32_t b[9];
    uint32_t zw[8];
    uint32_t c0;
    uint32_t c1;
    uint32_t c2;
    uint32_t c3;
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
    uint32_t d3;
    uint32_t e0;
    uint32_t e1;
    uint32_t e2;
    uint32_t e3;
    if (len >= 16)
    {
      src = buf;
      buf += 16;
      len -= 16;
    }
    else
    {
      memcpy(tmp, buf, len);
      memset(tmp + len, 0, (sizeof(tmp)) - len);
      src = tmp;
      len = 0;
    }
    yw[3] ^= br_dec32be(src);
    yw[2] ^= br_dec32be(src + 4);
    yw[1] ^= br_dec32be(src + 8);
    yw[0] ^= br_dec32be(src + 12);
    a[0] = yw[0];
    b[0] = hw[0];
    a[1] = yw[1];
    b[1] = hw[1];
    a[2] = a[0] ^ a[1];
    b[2] = b[0] ^ b[1];
    a[3] = yw[2];
    b[3] = hw[2];
    a[4] = yw[3];
    b[4] = hw[3];
    a[5] = a[3] ^ a[4];
    b[5] = b[3] ^ b[4];
    a[6] = a[0] ^ a[3];
    b[6] = b[0] ^ b[3];
    a[7] = a[1] ^ a[4];
    b[7] = b[1] ^ b[4];
    a[8] = a[6] ^ a[7];
    b[8] = b[6] ^ b[7];
    for (i = 0; i < 9; i++)
    {
      bmul(&b[i], &a[i], b[i], a[i]);
    }

    c0 = a[0];
    c1 = ((b[0] ^ a[2]) ^ a[0]) ^ a[1];
    c2 = ((a[1] ^ b[2]) ^ b[0]) ^ b[1];
    c3 = b[1];
    d0 = a[3];
    d1 = ((b[3] ^ a[5]) ^ a[3]) ^ a[4];
    d2 = ((a[4] ^ b[5]) ^ b[3]) ^ b[4];
    d3 = b[4];
    e0 = a[6];
    e1 = ((b[6] ^ a[8]) ^ a[6]) ^ a[7];
    e2 = ((a[7] ^ b[8]) ^ b[6]) ^ b[7];
    e3 = b[7];
    e0 ^= c0 ^ d0;
    e1 ^= c1 ^ d1;
    e2 ^= c2 ^ d2;
    e3 ^= c3 ^ d3;
    c2 ^= e0;
    c3 ^= e1;
    d0 ^= e2;
    d1 ^= e3;
    zw[0] = c0 << 1;
    zw[1] = (c1 << 1) | (c0 >> 31);
    zw[2] = (c2 << 1) | (c1 >> 31);
    zw[3] = (c3 << 1) | (c2 >> 31);
    zw[4] = (d0 << 1) | (c3 >> 31);
    zw[5] = (d1 << 1) | (d0 >> 31);
    zw[6] = (d2 << 1) | (d1 >> 31);
    zw[7] = (d3 << 1) | (d2 >> 31);
    for (i = 0; i < 4; i++)
    {
      uint32_t lw;
      lw = zw[i];
      zw[i + 4] ^= ((lw ^ (lw >> 1)) ^ (lw >> 2)) ^ (lw >> 7);
      zw[i + 3] ^= ((lw << 31) ^ (lw << 30)) ^ (lw << 25);
    }

    memcpy(yw, zw + 4, sizeof(yw));
  }

  br_enc32be(yb, yw[3]);
  br_enc32be(yb + 4, yw[2]);
  br_enc32be(yb + 8, yw[1]);
  br_enc32be(yb + 12, yw[0]);
}

