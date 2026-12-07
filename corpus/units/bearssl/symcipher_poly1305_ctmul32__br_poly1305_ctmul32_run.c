typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint32_t (*br_chacha20_run)(const void *key, const void *iv, uint32_t cc, void *data, size_t len);
inline static void br_enc16le(void *dst, unsigned int x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) x;
  buf[1] = (unsigned char) (x >> 8);
}

inline static unsigned int br_dec16le(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return ((unsigned int) buf[0]) | (((unsigned int) buf[1]) << 8);
}

inline static void br_enc32le(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) x;
  buf[1] = (unsigned char) (x >> 8);
  buf[2] = (unsigned char) (x >> 16);
  buf[3] = (unsigned char) (x >> 24);
}

inline static uint32_t br_dec32le(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return ((((uint32_t) buf[0]) | (((uint32_t) buf[1]) << 8)) | (((uint32_t) buf[2]) << 16)) | (((uint32_t) buf[3]) << 24);
}

inline static void br_enc64le(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32le(buf, (uint32_t) x);
  br_enc32le(buf + 4, (uint32_t) (x >> 32));
}

inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

static void poly1305_inner(uint32_t *a, const uint32_t *r, const void *data, size_t len)
{
  const unsigned char *buf;
  buf = data;
  while (len > 0)
  {
    unsigned char tmp[16];
    uint32_t b[10];
    unsigned int u;
    unsigned int v;
    uint32_t z;
    uint32_t cc1;
    uint32_t cc2;
    if (len < 16)
    {
      memset(tmp, 0, sizeof(tmp));
      memcpy(tmp, buf, len);
      buf = tmp;
      len = 16;
    }
    v = br_dec16le(buf);
    a[0] += v & 0x01FFF;
    v >>= 13;
    v |= buf[2] << 3;
    v |= buf[3] << 11;
    a[1] += v & 0x01FFF;
    v >>= 13;
    v |= buf[4] << 6;
    a[2] += v & 0x01FFF;
    v >>= 13;
    v |= buf[5] << 1;
    v |= buf[6] << 9;
    a[3] += v & 0x01FFF;
    v >>= 13;
    v |= buf[7] << 4;
    v |= buf[8] << 12;
    a[4] += v & 0x01FFF;
    v >>= 13;
    v |= buf[9] << 7;
    a[5] += v & 0x01FFF;
    v >>= 13;
    v |= buf[10] << 2;
    v |= buf[11] << 10;
    a[6] += v & 0x01FFF;
    v >>= 13;
    v |= buf[12] << 5;
    a[7] += v & 0x01FFF;
    v = br_dec16le(buf + 13);
    a[8] += v & 0x01FFF;
    v >>= 13;
    v |= buf[15] << 3;
    a[9] += v | 0x00800;
    cc1 = 0;
    for (u = 0; u < 10; u++)
    {
      uint32_t s;
      s = ((((cc1 + (((uint32_t) a[0]) * ((uint32_t) r[(u + 9) - 0]))) + (((uint32_t) a[1]) * ((uint32_t) r[(u + 9) - 1]))) + (((uint32_t) a[2]) * ((uint32_t) r[(u + 9) - 2]))) + (((uint32_t) a[3]) * ((uint32_t) r[(u + 9) - 3]))) + (((uint32_t) a[4]) * ((uint32_t) r[(u + 9) - 4]));
      b[u] = s & 0x1FFF;
      cc1 = s >> 13;
    }

    cc2 = 0;
    for (u = 0; u < 10; u++)
    {
      uint32_t s;
      s = (((((b[u] + cc2) + (((uint32_t) a[5]) * ((uint32_t) r[(u + 9) - 5]))) + (((uint32_t) a[6]) * ((uint32_t) r[(u + 9) - 6]))) + (((uint32_t) a[7]) * ((uint32_t) r[(u + 9) - 7]))) + (((uint32_t) a[8]) * ((uint32_t) r[(u + 9) - 8]))) + (((uint32_t) a[9]) * ((uint32_t) r[(u + 9) - 9]));
      b[u] = s & 0x1FFF;
      cc2 = s >> 13;
    }

    memcpy(a, b, sizeof(b));
    z = cc1 + cc2;
    z += (z << 2) + a[0];
    a[0] = z & 0x1FFF;
    a[1] += z >> 13;
    buf += 16;
    len -= 16;
  }

}

void br_poly1305_ctmul32_run(const void *key, const void *iv, void *data, size_t len, const void *aad, size_t aad_len, void *tag, br_chacha20_run ichacha, int encrypt)
{
  unsigned char pkey[32];
  unsigned char foot[16];
  uint32_t z;
  uint32_t r[19];
  uint32_t acc[10];
  uint32_t cc;
  uint32_t ctl;
  int i;
  memset(pkey, 0, sizeof(pkey));
  ichacha(key, iv, 0, pkey, sizeof(pkey));
  if (encrypt)
  {
    ichacha(key, iv, 1, data, len);
  }
  z = br_dec32le(pkey) & 0x03FFFFFF;
  r[9] = z & 0x1FFF;
  r[10] = z >> 13;
  z = (br_dec32le(pkey + 3) >> 2) & 0x03FFFF03;
  r[11] = z & 0x1FFF;
  r[12] = z >> 13;
  z = (br_dec32le(pkey + 6) >> 4) & 0x03FFC0FF;
  r[13] = z & 0x1FFF;
  r[14] = z >> 13;
  z = (br_dec32le(pkey + 9) >> 6) & 0x03F03FFF;
  r[15] = z & 0x1FFF;
  r[16] = z >> 13;
  z = (br_dec32le(pkey + 12) >> 8) & 0x000FFFFF;
  r[17] = z & 0x1FFF;
  r[18] = z >> 13;
  for (i = 0; i < 9; i++)
  {
    r[i] = ((uint32_t) 5) * ((uint32_t) r[i + 10]);
  }

  memset(acc, 0, sizeof(acc));
  br_enc64le(foot, (uint64_t) aad_len);
  br_enc64le(foot + 8, (uint64_t) len);
  poly1305_inner(acc, r, aad, aad_len);
  poly1305_inner(acc, r, data, len);
  poly1305_inner(acc, r, foot, sizeof(foot));
  cc = 0;
  for (i = 1; i < 10; i++)
  {
    z = acc[i] + cc;
    acc[i] = z & 0x1FFF;
    cc = z >> 13;
  }

  z = (acc[0] + cc) + (cc << 2);
  acc[0] = z & 0x1FFF;
  acc[1] += z >> 13;
  ctl = GT(acc[0], 0x1FFA);
  for (i = 1; i < 10; i++)
  {
    ctl &= EQ(acc[i], 0x1FFF);
  }

  acc[0] = MUX(ctl, acc[0] - 0x1FFB, acc[0]);
  for (i = 1; i < 10; i++)
  {
    acc[i] &= ~(-ctl);
  }

  z = (acc[0] + (acc[1] << 13)) + br_dec16le(pkey + 16);
  br_enc16le((unsigned char *) tag, z & 0xFFFF);
  z = ((z >> 16) + (acc[2] << 10)) + br_dec16le(pkey + 18);
  br_enc16le(((unsigned char *) tag) + 2, z & 0xFFFF);
  z = ((z >> 16) + (acc[3] << 7)) + br_dec16le(pkey + 20);
  br_enc16le(((unsigned char *) tag) + 4, z & 0xFFFF);
  z = ((z >> 16) + (acc[4] << 4)) + br_dec16le(pkey + 22);
  br_enc16le(((unsigned char *) tag) + 6, z & 0xFFFF);
  z = (((z >> 16) + (acc[5] << 1)) + (acc[6] << 14)) + br_dec16le(pkey + 24);
  br_enc16le(((unsigned char *) tag) + 8, z & 0xFFFF);
  z = ((z >> 16) + (acc[7] << 11)) + br_dec16le(pkey + 26);
  br_enc16le(((unsigned char *) tag) + 10, z & 0xFFFF);
  z = ((z >> 16) + (acc[8] << 8)) + br_dec16le(pkey + 28);
  br_enc16le(((unsigned char *) tag) + 12, z & 0xFFFF);
  z = ((z >> 16) + (acc[9] << 5)) + br_dec16le(pkey + 30);
  br_enc16le(((unsigned char *) tag) + 14, z & 0xFFFF);
  if (!encrypt)
  {
    ichacha(key, iv, 1, data, len);
  }
}

