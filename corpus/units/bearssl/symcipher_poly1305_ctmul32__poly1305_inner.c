typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
inline static unsigned int br_dec16le(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return ((unsigned int) buf[0]) | (((unsigned int) buf[1]) << 8);
}

void poly1305_inner(uint32_t *a, const uint32_t *r, const void *data, size_t len)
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

