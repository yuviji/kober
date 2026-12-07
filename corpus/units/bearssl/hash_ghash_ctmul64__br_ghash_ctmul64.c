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

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

inline static uint64_t br_dec64be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((uint64_t) br_dec32be(buf)) << 32) | ((uint64_t) br_dec32be(buf + 4));
}

inline static uint64_t bmul64(uint64_t x, uint64_t y)
{
  uint64_t x0;
  uint64_t x1;
  uint64_t x2;
  uint64_t x3;
  uint64_t y0;
  uint64_t y1;
  uint64_t y2;
  uint64_t y3;
  uint64_t z0;
  uint64_t z1;
  uint64_t z2;
  uint64_t z3;
  x0 = x & ((uint64_t) 0x1111111111111111);
  x1 = x & ((uint64_t) 0x2222222222222222);
  x2 = x & ((uint64_t) 0x4444444444444444);
  x3 = x & ((uint64_t) 0x8888888888888888);
  y0 = y & ((uint64_t) 0x1111111111111111);
  y1 = y & ((uint64_t) 0x2222222222222222);
  y2 = y & ((uint64_t) 0x4444444444444444);
  y3 = y & ((uint64_t) 0x8888888888888888);
  z0 = (((x0 * y0) ^ (x1 * y3)) ^ (x2 * y2)) ^ (x3 * y1);
  z1 = (((x0 * y1) ^ (x1 * y0)) ^ (x2 * y3)) ^ (x3 * y2);
  z2 = (((x0 * y2) ^ (x1 * y1)) ^ (x2 * y0)) ^ (x3 * y3);
  z3 = (((x0 * y3) ^ (x1 * y2)) ^ (x2 * y1)) ^ (x3 * y0);
  z0 &= (uint64_t) 0x1111111111111111;
  z1 &= (uint64_t) 0x2222222222222222;
  z2 &= (uint64_t) 0x4444444444444444;
  z3 &= (uint64_t) 0x8888888888888888;
  return ((z0 | z1) | z2) | z3;
}

static uint64_t rev64(uint64_t x)
{
  do
  {
    x = ((x & ((uint64_t) 0x5555555555555555)) << 1) | ((x >> 1) & ((uint64_t) 0x5555555555555555));
  }
  while (0);
  do
  {
    x = ((x & ((uint64_t) 0x3333333333333333)) << 2) | ((x >> 2) & ((uint64_t) 0x3333333333333333));
  }
  while (0);
  do
  {
    x = ((x & ((uint64_t) 0x0F0F0F0F0F0F0F0F)) << 4) | ((x >> 4) & ((uint64_t) 0x0F0F0F0F0F0F0F0F));
  }
  while (0);
  do
  {
    x = ((x & ((uint64_t) 0x00FF00FF00FF00FF)) << 8) | ((x >> 8) & ((uint64_t) 0x00FF00FF00FF00FF));
  }
  while (0);
  do
  {
    x = ((x & ((uint64_t) 0x0000FFFF0000FFFF)) << 16) | ((x >> 16) & ((uint64_t) 0x0000FFFF0000FFFF));
  }
  while (0);
  return (x << 32) | (x >> 32);
}

void br_ghash_ctmul64(void *y, const void *h, const void *data, size_t len)
{
  const unsigned char *buf;
  const unsigned char *hb;
  unsigned char *yb;
  uint64_t y0;
  uint64_t y1;
  uint64_t h0;
  uint64_t h1;
  uint64_t h2;
  uint64_t h0r;
  uint64_t h1r;
  uint64_t h2r;
  buf = data;
  yb = y;
  hb = h;
  y1 = br_dec64be(yb);
  y0 = br_dec64be(yb + 8);
  h1 = br_dec64be(hb);
  h0 = br_dec64be(hb + 8);
  h0r = rev64(h0);
  h1r = rev64(h1);
  h2 = h0 ^ h1;
  h2r = h0r ^ h1r;
  while (len > 0)
  {
    const unsigned char *src;
    unsigned char tmp[16];
    uint64_t y0r;
    uint64_t y1r;
    uint64_t y2;
    uint64_t y2r;
    uint64_t z0;
    uint64_t z1;
    uint64_t z2;
    uint64_t z0h;
    uint64_t z1h;
    uint64_t z2h;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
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
    y1 ^= br_dec64be(src);
    y0 ^= br_dec64be(src + 8);
    y0r = rev64(y0);
    y1r = rev64(y1);
    y2 = y0 ^ y1;
    y2r = y0r ^ y1r;
    z0 = bmul64(y0, h0);
    z1 = bmul64(y1, h1);
    z2 = bmul64(y2, h2);
    z0h = bmul64(y0r, h0r);
    z1h = bmul64(y1r, h1r);
    z2h = bmul64(y2r, h2r);
    z2 ^= z0 ^ z1;
    z2h ^= z0h ^ z1h;
    z0h = rev64(z0h) >> 1;
    z1h = rev64(z1h) >> 1;
    z2h = rev64(z2h) >> 1;
    v0 = z0;
    v1 = z0h ^ z2;
    v2 = z1 ^ z2h;
    v3 = z1h;
    v3 = (v3 << 1) | (v2 >> 63);
    v2 = (v2 << 1) | (v1 >> 63);
    v1 = (v1 << 1) | (v0 >> 63);
    v0 = v0 << 1;
    v2 ^= ((v0 ^ (v0 >> 1)) ^ (v0 >> 2)) ^ (v0 >> 7);
    v1 ^= ((v0 << 63) ^ (v0 << 62)) ^ (v0 << 57);
    v3 ^= ((v1 ^ (v1 >> 1)) ^ (v1 >> 2)) ^ (v1 >> 7);
    v2 ^= ((v1 << 63) ^ (v1 << 62)) ^ (v1 << 57);
    y0 = v2;
    y1 = v3;
  }

  br_enc64be(yb, y1);
  br_enc64be(yb + 8, y0);
}

