int isdigit(int);
typedef unsigned long size_t;
unsigned long strtoul(const char * restrict, char ** restrict, int);
int sprintf(char * restrict, const char * restrict, ...);
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
int strncmp(const char *, const char *, size_t);
typedef unsigned char uint8_t;
typedef unsigned long uint64_t;
struct sha512
{
  uint64_t len;
  uint64_t h[8];
  uint8_t buf[128];
};
static uint64_t ror(uint64_t n, int k)
{
  return (n >> k) | (n << (64 - k));
}

static const uint64_t K[80] = {0x428a2f98d728ae22ULL, 0x7137449123ef65cdULL, 0xb5c0fbcfec4d3b2fULL, 0xe9b5dba58189dbbcULL, 0x3956c25bf348b538ULL, 0x59f111f1b605d019ULL, 0x923f82a4af194f9bULL, 0xab1c5ed5da6d8118ULL, 0xd807aa98a3030242ULL, 0x12835b0145706fbeULL, 0x243185be4ee4b28cULL, 0x550c7dc3d5ffb4e2ULL, 0x72be5d74f27b896fULL, 0x80deb1fe3b1696b1ULL, 0x9bdc06a725c71235ULL, 0xc19bf174cf692694ULL, 0xe49b69c19ef14ad2ULL, 0xefbe4786384f25e3ULL, 0x0fc19dc68b8cd5b5ULL, 0x240ca1cc77ac9c65ULL, 0x2de92c6f592b0275ULL, 0x4a7484aa6ea6e483ULL, 0x5cb0a9dcbd41fbd4ULL, 0x76f988da831153b5ULL, 0x983e5152ee66dfabULL, 0xa831c66d2db43210ULL, 0xb00327c898fb213fULL, 0xbf597fc7beef0ee4ULL, 0xc6e00bf33da88fc2ULL, 0xd5a79147930aa725ULL, 0x06ca6351e003826fULL, 0x142929670a0e6e70ULL, 0x27b70a8546d22ffcULL, 0x2e1b21385c26c926ULL, 0x4d2c6dfc5ac42aedULL, 0x53380d139d95b3dfULL, 0x650a73548baf63deULL, 0x766a0abb3c77b2a8ULL, 0x81c2c92e47edaee6ULL, 0x92722c851482353bULL, 0xa2bfe8a14cf10364ULL, 0xa81a664bbc423001ULL, 0xc24b8b70d0f89791ULL, 0xc76c51a30654be30ULL, 0xd192e819d6ef5218ULL, 0xd69906245565a910ULL, 0xf40e35855771202aULL, 0x106aa07032bbd1b8ULL, 0x19a4c116b8d2d0c8ULL, 0x1e376c085141ab53ULL, 0x2748774cdf8eeb99ULL, 0x34b0bcb5e19b48a8ULL, 0x391c0cb3c5c95a63ULL, 0x4ed8aa4ae3418acbULL, 0x5b9cca4f7763e373ULL, 0x682e6ff3d6b2b8a3ULL, 0x748f82ee5defb2fcULL, 0x78a5636f43172f60ULL, 0x84c87814a1f0ab72ULL, 0x8cc702081a6439ecULL, 0x90befffa23631e28ULL, 0xa4506cebde82bde9ULL, 0xbef9a3f7b2c67915ULL, 0xc67178f2e372532bULL, 0xca273eceea26619cULL, 0xd186b8c721c0c207ULL, 0xeada7dd6cde0eb1eULL, 0xf57d4f7fee6ed178ULL, 0x06f067aa72176fbaULL, 0x0a637dc5a2c898a6ULL, 0x113f9804bef90daeULL, 0x1b710b35131c471bULL, 0x28db77f523047d84ULL, 0x32caab7b40c72493ULL, 0x3c9ebe0a15c9bebcULL, 0x431d67c49c100d4cULL, 0x4cc5d4becb3e42b6ULL, 0x597f299cfc657e2aULL, 0x5fcb6fab3ad6faecULL, 0x6c44198c4a475817ULL};
static void processblock(struct sha512 *s, const uint8_t *buf)
{
  uint64_t W[80];
  uint64_t t1;
  uint64_t t2;
  uint64_t a;
  uint64_t b;
  uint64_t c;
  uint64_t d;
  uint64_t e;
  uint64_t f;
  uint64_t g;
  uint64_t h;
  int i;
  for (i = 0; i < 16; i++)
  {
    W[i] = ((uint64_t) buf[8 * i]) << 56;
    W[i] |= ((uint64_t) buf[(8 * i) + 1]) << 48;
    W[i] |= ((uint64_t) buf[(8 * i) + 2]) << 40;
    W[i] |= ((uint64_t) buf[(8 * i) + 3]) << 32;
    W[i] |= ((uint64_t) buf[(8 * i) + 4]) << 24;
    W[i] |= ((uint64_t) buf[(8 * i) + 5]) << 16;
    W[i] |= ((uint64_t) buf[(8 * i) + 6]) << 8;
    W[i] |= buf[(8 * i) + 7];
  }

  for (; i < 80; i++)
    W[i] = ((((ror(W[i - 2], 19) ^ ror(W[i - 2], 61)) ^ (W[i - 2] >> 6)) + W[i - 7]) + ((ror(W[i - 15], 1) ^ ror(W[i - 15], 8)) ^ (W[i - 15] >> 7))) + W[i - 16];

  a = s->h[0];
  b = s->h[1];
  c = s->h[2];
  d = s->h[3];
  e = s->h[4];
  f = s->h[5];
  g = s->h[6];
  h = s->h[7];
  for (i = 0; i < 80; i++)
  {
    t1 = (((h + ((ror(e, 14) ^ ror(e, 18)) ^ ror(e, 41))) + (g ^ (e & (f ^ g)))) + K[i]) + W[i];
    t2 = ((ror(a, 28) ^ ror(a, 34)) ^ ror(a, 39)) + ((a & b) | (c & (a | b)));
    h = g;
    g = f;
    f = e;
    e = d + t1;
    d = c;
    c = b;
    b = a;
    a = t1 + t2;
  }

  s->h[0] += a;
  s->h[1] += b;
  s->h[2] += c;
  s->h[3] += d;
  s->h[4] += e;
  s->h[5] += f;
  s->h[6] += g;
  s->h[7] += h;
}

static void pad(struct sha512 *s)
{
  unsigned int r = s->len % 128;
  s->buf[r++] = 0x80;
  if (r > 112)
  {
    memset(s->buf + r, 0, 128 - r);
    r = 0;
    processblock(s, s->buf);
  }
  memset(s->buf + r, 0, 120 - r);
  s->len *= 8;
  s->buf[120] = s->len >> 56;
  s->buf[121] = s->len >> 48;
  s->buf[122] = s->len >> 40;
  s->buf[123] = s->len >> 32;
  s->buf[124] = s->len >> 24;
  s->buf[125] = s->len >> 16;
  s->buf[126] = s->len >> 8;
  s->buf[127] = s->len;
  processblock(s, s->buf);
}

static void sha512_init(struct sha512 *s)
{
  s->len = 0;
  s->h[0] = 0x6a09e667f3bcc908ULL;
  s->h[1] = 0xbb67ae8584caa73bULL;
  s->h[2] = 0x3c6ef372fe94f82bULL;
  s->h[3] = 0xa54ff53a5f1d36f1ULL;
  s->h[4] = 0x510e527fade682d1ULL;
  s->h[5] = 0x9b05688c2b3e6c1fULL;
  s->h[6] = 0x1f83d9abfb41bd6bULL;
  s->h[7] = 0x5be0cd19137e2179ULL;
}

static void sha512_sum(struct sha512 *s, uint8_t *md)
{
  int i;
  pad(s);
  for (i = 0; i < 8; i++)
  {
    md[8 * i] = s->h[i] >> 56;
    md[(8 * i) + 1] = s->h[i] >> 48;
    md[(8 * i) + 2] = s->h[i] >> 40;
    md[(8 * i) + 3] = s->h[i] >> 32;
    md[(8 * i) + 4] = s->h[i] >> 24;
    md[(8 * i) + 5] = s->h[i] >> 16;
    md[(8 * i) + 6] = s->h[i] >> 8;
    md[(8 * i) + 7] = s->h[i];
  }

}

static void sha512_update(struct sha512 *s, const void *m, unsigned long len)
{
  const uint8_t *p = m;
  unsigned int r = s->len % 128;
  s->len += len;
  if (r)
  {
    if (len < (128 - r))
    {
      memcpy(s->buf + r, p, len);
      return;
    }
    memcpy(s->buf + r, p, 128 - r);
    len -= 128 - r;
    p += 128 - r;
    processblock(s, s->buf);
  }
  for (; len >= 128; len -= 128, p += 128)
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

static void hashmd(struct sha512 *s, unsigned int n, const void *md)
{
  unsigned int i;
  for (i = n; i > 64; i -= 64)
    sha512_update(s, md, 64);

  sha512_update(s, md, i);
}

static char *sha512crypt(const char *key, const char *setting, char *output)
{
  struct sha512 ctx;
  unsigned char md[64];
  unsigned char kmd[64];
  unsigned char smd[64];
  unsigned int i;
  unsigned int r;
  unsigned int klen;
  unsigned int slen;
  char rounds[20] = "";
  const char *salt;
  char *p;
  for (i = 0; (i <= 256) && key[i]; i++)
    ;

  if (i > 256)
    return 0;
  klen = i;
  if (strncmp(setting, "$6$", 3) != 0)
    return 0;
  salt = setting + 3;
  r = 5000;
  if (strncmp(salt, "rounds=", (sizeof("rounds=")) - 1) == 0)
  {
    unsigned long u;
    char *end;
    salt += (sizeof("rounds=")) - 1;
    if (!((0) ? (isdigit(*salt)) : ((((unsigned int) (*salt)) - '0') < 10)))
      return 0;
    u = strtoul(salt, &end, 10);
    if ((*end) != '$')
      return 0;
    salt = end + 1;
    if (u < 1000)
      r = 1000;
    else
      if (u > 9999999)
      return 0;
    else
      r = u;
    sprintf(rounds, "rounds=%u$", r);
  }
  for (i = 0; ((i < 16) && salt[i]) && (salt[i] != '$'); i++)
    if ((salt[i] == '\n') || (salt[i] == ':'))
    return 0;

  slen = i;
  sha512_init(&ctx);
  sha512_update(&ctx, key, klen);
  sha512_update(&ctx, salt, slen);
  sha512_update(&ctx, key, klen);
  sha512_sum(&ctx, md);
  sha512_init(&ctx);
  sha512_update(&ctx, key, klen);
  sha512_update(&ctx, salt, slen);
  hashmd(&ctx, klen, md);
  for (i = klen; i > 0; i >>= 1)
    if (i & 1)
    sha512_update(&ctx, md, sizeof(md));
  else
    sha512_update(&ctx, key, klen);

  sha512_sum(&ctx, md);
  sha512_init(&ctx);
  for (i = 0; i < klen; i++)
    sha512_update(&ctx, key, klen);

  sha512_sum(&ctx, kmd);
  sha512_init(&ctx);
  for (i = 0; i < (16 + md[0]); i++)
    sha512_update(&ctx, salt, slen);

  sha512_sum(&ctx, smd);
  for (i = 0; i < r; i++)
  {
    sha512_init(&ctx);
    if (i % 2)
      hashmd(&ctx, klen, kmd);
    else
      sha512_update(&ctx, md, sizeof(md));
    if (i % 3)
      sha512_update(&ctx, smd, slen);
    if (i % 7)
      hashmd(&ctx, klen, kmd);
    if (i % 2)
      sha512_update(&ctx, md, sizeof(md));
    else
      hashmd(&ctx, klen, kmd);
    sha512_sum(&ctx, md);
  }

  p = output;
  p += sprintf(p, "$6$%s%.*s$", rounds, slen, salt);
  static const unsigned char perm[][3] = {0, 21, 42, 22, 43, 1, 44, 2, 23, 3, 24, 45, 25, 46, 4, 47, 5, 26, 6, 27, 48, 28, 49, 7, 50, 8, 29, 9, 30, 51, 31, 52, 10, 53, 11, 32, 12, 33, 54, 34, 55, 13, 56, 14, 35, 15, 36, 57, 37, 58, 16, 59, 17, 38, 18, 39, 60, 40, 61, 19, 62, 20, 41};
  for (i = 0; i < 21; i++)
    p = to64(p, ((md[perm[i][0]] << 16) | (md[perm[i][1]] << 8)) | md[perm[i][2]], 4);

  p = to64(p, md[63], 2);
  *p = 0;
  return output;
}

char *__crypt_sha512(const char *key, const char *setting, char *output)
{
  static const char testkey[] = "Xy01@#\x01\x02\x80\x7f\xff\r\n\x81\t !";
  static const char testsetting[] = "$6$rounds=1234$abc0123456789$";
  static const char testhash[] = "$6$rounds=1234$abc0123456789$BCpt8zLrc/RcyuXmCDOE1ALqMXB2MH6n1g891HhFj8.w7LxGv.FTkqq6Vxc/km3Y0jE0j24jY5PIv/oOu6reg1";
  char testbuf[128];
  char *p;
  char *q;
  p = sha512crypt(key, setting, output);
  q = sha512crypt(testkey, testsetting, testbuf);
  if (((!p) || (q != testbuf)) || memcmp(testbuf, testhash, sizeof(testhash)))
    return "*";
  return p;
}

