typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint32_t (*br_chacha20_run)(const void *key, const void *iv, uint32_t cc, void *data, size_t len);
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

static void poly1305_inner(uint32_t *acc, const uint32_t *r, const void *data, size_t len)
{
  const unsigned char *buf;
  uint32_t a0;
  uint32_t a1;
  uint32_t a2;
  uint32_t a3;
  uint32_t a4;
  uint32_t r0;
  uint32_t r1;
  uint32_t r2;
  uint32_t r3;
  uint32_t r4;
  uint32_t u1;
  uint32_t u2;
  uint32_t u3;
  uint32_t u4;
  r0 = r[0];
  r1 = r[1];
  r2 = r[2];
  r3 = r[3];
  r4 = r[4];
  u1 = r1 * 5;
  u2 = r2 * 5;
  u3 = r3 * 5;
  u4 = r4 * 5;
  a0 = acc[0];
  a1 = acc[1];
  a2 = acc[2];
  a3 = acc[3];
  a4 = acc[4];
  buf = data;
  while (len > 0)
  {
    uint64_t w0;
    uint64_t w1;
    uint64_t w2;
    uint64_t w3;
    uint64_t w4;
    uint64_t c;
    unsigned char tmp[16];
    if (len < 16)
    {
      memset(tmp, 0, sizeof(tmp));
      memcpy(tmp, buf, len);
      buf = tmp;
      len = 16;
    }
    a0 += br_dec32le(buf) & 0x03FFFFFF;
    a1 += (br_dec32le(buf + 3) >> 2) & 0x03FFFFFF;
    a2 += (br_dec32le(buf + 6) >> 4) & 0x03FFFFFF;
    a3 += (br_dec32le(buf + 9) >> 6) & 0x03FFFFFF;
    a4 += (br_dec32le(buf + 12) >> 8) | 0x01000000;
    w0 = ((((((uint64_t) a0) * ((uint64_t) r0)) + (((uint64_t) a1) * ((uint64_t) u4))) + (((uint64_t) a2) * ((uint64_t) u3))) + (((uint64_t) a3) * ((uint64_t) u2))) + (((uint64_t) a4) * ((uint64_t) u1));
    w1 = ((((((uint64_t) a0) * ((uint64_t) r1)) + (((uint64_t) a1) * ((uint64_t) r0))) + (((uint64_t) a2) * ((uint64_t) u4))) + (((uint64_t) a3) * ((uint64_t) u3))) + (((uint64_t) a4) * ((uint64_t) u2));
    w2 = ((((((uint64_t) a0) * ((uint64_t) r2)) + (((uint64_t) a1) * ((uint64_t) r1))) + (((uint64_t) a2) * ((uint64_t) r0))) + (((uint64_t) a3) * ((uint64_t) u4))) + (((uint64_t) a4) * ((uint64_t) u3));
    w3 = ((((((uint64_t) a0) * ((uint64_t) r3)) + (((uint64_t) a1) * ((uint64_t) r2))) + (((uint64_t) a2) * ((uint64_t) r1))) + (((uint64_t) a3) * ((uint64_t) r0))) + (((uint64_t) a4) * ((uint64_t) u4));
    w4 = ((((((uint64_t) a0) * ((uint64_t) r4)) + (((uint64_t) a1) * ((uint64_t) r3))) + (((uint64_t) a2) * ((uint64_t) r2))) + (((uint64_t) a3) * ((uint64_t) r1))) + (((uint64_t) a4) * ((uint64_t) r0));
    c = w0 >> 26;
    a0 = ((uint32_t) w0) & 0x3FFFFFF;
    w1 += c;
    c = w1 >> 26;
    a1 = ((uint32_t) w1) & 0x3FFFFFF;
    w2 += c;
    c = w2 >> 26;
    a2 = ((uint32_t) w2) & 0x3FFFFFF;
    w3 += c;
    c = w3 >> 26;
    a3 = ((uint32_t) w3) & 0x3FFFFFF;
    w4 += c;
    c = w4 >> 26;
    a4 = ((uint32_t) w4) & 0x3FFFFFF;
    a0 += ((uint32_t) c) * 5;
    a1 += a0 >> 26;
    a0 &= 0x3FFFFFF;
    buf += 16;
    len -= 16;
  }

  acc[0] = a0;
  acc[1] = a1;
  acc[2] = a2;
  acc[3] = a3;
  acc[4] = a4;
}

void br_poly1305_ctmul_run(const void *key, const void *iv, void *data, size_t len, const void *aad, size_t aad_len, void *tag, br_chacha20_run ichacha, int encrypt)
{
  unsigned char pkey[32];
  unsigned char foot[16];
  uint32_t r[5];
  uint32_t acc[5];
  uint32_t cc;
  uint32_t ctl;
  uint32_t hi;
  uint64_t w;
  int i;
  memset(pkey, 0, sizeof(pkey));
  ichacha(key, iv, 0, pkey, sizeof(pkey));
  if (encrypt)
  {
    ichacha(key, iv, 1, data, len);
  }
  r[0] = br_dec32le(pkey) & 0x03FFFFFF;
  r[1] = (br_dec32le(pkey + 3) >> 2) & 0x03FFFF03;
  r[2] = (br_dec32le(pkey + 6) >> 4) & 0x03FFC0FF;
  r[3] = (br_dec32le(pkey + 9) >> 6) & 0x03F03FFF;
  r[4] = (br_dec32le(pkey + 12) >> 8) & 0x000FFFFF;
  memset(acc, 0, sizeof(acc));
  br_enc64le(foot, (uint64_t) aad_len);
  br_enc64le(foot + 8, (uint64_t) len);
  poly1305_inner(acc, r, aad, aad_len);
  poly1305_inner(acc, r, data, len);
  poly1305_inner(acc, r, foot, sizeof(foot));
  cc = 0;
  for (i = 1; i <= 6; i++)
  {
    int j;
    j = (i >= 5) ? (i - 5) : (i);
    acc[j] += cc;
    cc = acc[j] >> 26;
    acc[j] &= 0x03FFFFFF;
  }

  ctl = GT(acc[0], 0x03FFFFFA);
  for (i = 1; i < 5; i++)
  {
    ctl &= EQ(acc[i], 0x03FFFFFF);
  }

  cc = 5;
  for (i = 0; i < 5; i++)
  {
    uint32_t t;
    t = acc[i] + cc;
    cc = t >> 26;
    t &= 0x03FFFFFF;
    acc[i] = MUX(ctl, t, acc[i]);
  }

  w = (((uint64_t) acc[0]) + (((uint64_t) acc[1]) << 26)) + br_dec32le(pkey + 16);
  br_enc32le((unsigned char *) tag, (uint32_t) w);
  w = ((w >> 32) + (((uint64_t) acc[2]) << 20)) + br_dec32le(pkey + 20);
  br_enc32le(((unsigned char *) tag) + 4, (uint32_t) w);
  w = ((w >> 32) + (((uint64_t) acc[3]) << 14)) + br_dec32le(pkey + 24);
  br_enc32le(((unsigned char *) tag) + 8, (uint32_t) w);
  hi = (((uint32_t) (w >> 32)) + (acc[4] << 8)) + br_dec32le(pkey + 28);
  br_enc32le(((unsigned char *) tag) + 12, hi);
  if (!encrypt)
  {
    ichacha(key, iv, 1, data, len);
  }
}

