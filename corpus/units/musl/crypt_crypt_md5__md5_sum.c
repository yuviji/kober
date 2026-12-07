typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
struct md5
{
  uint64_t len;
  uint32_t h[4];
  uint8_t buf[64];
};
static uint32_t rol(uint32_t n, int k)
{
  return (n << k) | (n >> (32 - k));
}

static const uint32_t tab[64] = {0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821, 0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8, 0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70, 0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665, 0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};
static void processblock(struct md5 *s, const uint8_t *buf)
{
  uint32_t i;
  uint32_t W[16];
  uint32_t a;
  uint32_t b;
  uint32_t c;
  uint32_t d;
  for (i = 0; i < 16; i++)
  {
    W[i] = buf[4 * i];
    W[i] |= ((uint32_t) buf[(4 * i) + 1]) << 8;
    W[i] |= ((uint32_t) buf[(4 * i) + 2]) << 16;
    W[i] |= ((uint32_t) buf[(4 * i) + 3]) << 24;
  }

  a = s->h[0];
  b = s->h[1];
  c = s->h[2];
  d = s->h[3];
  i = 0;
  while (i < 16)
  {
    a += ((d ^ (b & (c ^ d))) + W[i]) + tab[i];
    a = rol(a, 7) + b;
    i++;
    d += ((c ^ (a & (b ^ c))) + W[i]) + tab[i];
    d = rol(d, 12) + a;
    i++;
    c += ((b ^ (d & (a ^ b))) + W[i]) + tab[i];
    c = rol(c, 17) + d;
    i++;
    b += ((a ^ (c & (d ^ a))) + W[i]) + tab[i];
    b = rol(b, 22) + c;
    i++;
  }

  while (i < 32)
  {
    a += ((c ^ (d & (c ^ b))) + W[((5 * i) + 1) % 16]) + tab[i];
    a = rol(a, 5) + b;
    i++;
    d += ((b ^ (c & (b ^ a))) + W[((5 * i) + 1) % 16]) + tab[i];
    d = rol(d, 9) + a;
    i++;
    c += ((a ^ (b & (a ^ d))) + W[((5 * i) + 1) % 16]) + tab[i];
    c = rol(c, 14) + d;
    i++;
    b += ((d ^ (a & (d ^ c))) + W[((5 * i) + 1) % 16]) + tab[i];
    b = rol(b, 20) + c;
    i++;
  }

  while (i < 48)
  {
    a += (((b ^ c) ^ d) + W[((3 * i) + 5) % 16]) + tab[i];
    a = rol(a, 4) + b;
    i++;
    d += (((a ^ b) ^ c) + W[((3 * i) + 5) % 16]) + tab[i];
    d = rol(d, 11) + a;
    i++;
    c += (((d ^ a) ^ b) + W[((3 * i) + 5) % 16]) + tab[i];
    c = rol(c, 16) + d;
    i++;
    b += (((c ^ d) ^ a) + W[((3 * i) + 5) % 16]) + tab[i];
    b = rol(b, 23) + c;
    i++;
  }

  while (i < 64)
  {
    a += ((c ^ (b | (~d))) + W[(7 * i) % 16]) + tab[i];
    a = rol(a, 6) + b;
    i++;
    d += ((b ^ (a | (~c))) + W[(7 * i) % 16]) + tab[i];
    d = rol(d, 10) + a;
    i++;
    c += ((a ^ (d | (~b))) + W[(7 * i) % 16]) + tab[i];
    c = rol(c, 15) + d;
    i++;
    b += ((d ^ (c | (~a))) + W[(7 * i) % 16]) + tab[i];
    b = rol(b, 21) + c;
    i++;
  }

  s->h[0] += a;
  s->h[1] += b;
  s->h[2] += c;
  s->h[3] += d;
}

static void pad(struct md5 *s)
{
  unsigned int r = s->len % 64;
  s->buf[r++] = 0x80;
  if (r > 56)
  {
    memset(s->buf + r, 0, 64 - r);
    r = 0;
    processblock(s, s->buf);
  }
  memset(s->buf + r, 0, 56 - r);
  s->len *= 8;
  s->buf[56] = s->len;
  s->buf[57] = s->len >> 8;
  s->buf[58] = s->len >> 16;
  s->buf[59] = s->len >> 24;
  s->buf[60] = s->len >> 32;
  s->buf[61] = s->len >> 40;
  s->buf[62] = s->len >> 48;
  s->buf[63] = s->len >> 56;
  processblock(s, s->buf);
}

void md5_sum(struct md5 *s, uint8_t *md)
{
  int i;
  pad(s);
  for (i = 0; i < 4; i++)
  {
    md[4 * i] = s->h[i];
    md[(4 * i) + 1] = s->h[i] >> 8;
    md[(4 * i) + 2] = s->h[i] >> 16;
    md[(4 * i) + 3] = s->h[i] >> 24;
  }

}

