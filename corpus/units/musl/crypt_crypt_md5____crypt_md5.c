typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
int strncmp(const char *, const char *, size_t);
size_t strnlen(const char *, size_t);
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

static void md5_init(struct md5 *s)
{
  s->len = 0;
  s->h[0] = 0x67452301;
  s->h[1] = 0xefcdab89;
  s->h[2] = 0x98badcfe;
  s->h[3] = 0x10325476;
}

static void md5_sum(struct md5 *s, uint8_t *md)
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

static void md5_update(struct md5 *s, const void *m, unsigned long len)
{
  const uint8_t *p = m;
  unsigned int r = s->len % 64;
  s->len += len;
  if (r)
  {
    if (len < (64 - r))
    {
      memcpy(s->buf + r, p, len);
      return;
    }
    memcpy(s->buf + r, p, 64 - r);
    len -= 64 - r;
    p += 64 - r;
    processblock(s, s->buf);
  }
  for (; len >= 64; len -= 64, p += 64)
    processblock(s, p);

  memcpy(s->buf, p, len);
}

static const unsigned char b64[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
static char *to64(char *s, unsigned int u, int n)
{
  while ((--n) >= 0)
  {
    *(s++) = b64[u % 64];
    u /= 64;
  }

  return s;
}

static char *md5crypt(const char *key, const char *setting, char *output)
{
  struct md5 ctx;
  unsigned char md[16];
  unsigned int i;
  unsigned int klen;
  unsigned int slen;
  const char *salt;
  char *p;
  klen = strnlen(key, 30000 + 1);
  if (klen > 30000)
    return 0;
  if (strncmp(setting, "$1$", 3) != 0)
    return 0;
  salt = setting + 3;
  for (i = 0; ((i < 8) && salt[i]) && (salt[i] != '$'); i++)
    ;

  slen = i;
  md5_init(&ctx);
  md5_update(&ctx, key, klen);
  md5_update(&ctx, salt, slen);
  md5_update(&ctx, key, klen);
  md5_sum(&ctx, md);
  md5_init(&ctx);
  md5_update(&ctx, key, klen);
  md5_update(&ctx, setting, 3 + slen);
  for (i = klen; i > (sizeof(md)); i -= sizeof(md))
    md5_update(&ctx, md, sizeof(md));

  md5_update(&ctx, md, i);
  md[0] = 0;
  for (i = klen; i; i >>= 1)
    if (i & 1)
    md5_update(&ctx, md, 1);
  else
    md5_update(&ctx, key, 1);

  md5_sum(&ctx, md);
  for (i = 0; i < 1000; i++)
  {
    md5_init(&ctx);
    if (i % 2)
      md5_update(&ctx, key, klen);
    else
      md5_update(&ctx, md, sizeof(md));
    if (i % 3)
      md5_update(&ctx, salt, slen);
    if (i % 7)
      md5_update(&ctx, key, klen);
    if (i % 2)
      md5_update(&ctx, md, sizeof(md));
    else
      md5_update(&ctx, key, klen);
    md5_sum(&ctx, md);
  }

  memcpy(output, setting, 3 + slen);
  p = (output + 3) + slen;
  *(p++) = '$';
  static const unsigned char perm[][3] = {0, 6, 12, 1, 7, 13, 2, 8, 14, 3, 9, 15, 4, 10, 5};
  for (i = 0; i < 5; i++)
    p = to64(p, ((md[perm[i][0]] << 16) | (md[perm[i][1]] << 8)) | md[perm[i][2]], 4);

  p = to64(p, md[11], 2);
  *p = 0;
  return output;
}

char *__crypt_md5(const char *key, const char *setting, char *output)
{
  static const char testkey[] = "Xy01@#\x01\x02\x80\x7f\xff\r\n\x81\t !";
  static const char testsetting[] = "$1$abcd0123$";
  static const char testhash[] = "$1$abcd0123$9Qcg8DyviekV3tDGMZynJ1";
  char testbuf[64];
  char *p;
  char *q;
  p = md5crypt(key, setting, output);
  q = md5crypt(testkey, testsetting, testbuf);
  if (((!p) || (q != testbuf)) || memcmp(testbuf, testhash, sizeof(testhash)))
    return "*";
  return p;
}

