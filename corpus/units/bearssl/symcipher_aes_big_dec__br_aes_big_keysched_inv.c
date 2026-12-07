typedef unsigned long size_t;
typedef unsigned int uint32_t;
unsigned int br_aes_keysched(uint32_t *skey, const void *key, size_t key_len);
static unsigned int mul2(unsigned int x)
{
  x <<= 1;
  return x ^ (((unsigned int) (-((int) (x >> 8)))) & 0x11B);
}

static unsigned int mul9(unsigned int x)
{
  return x ^ mul2(mul2(mul2(x)));
}

static unsigned int mulb(unsigned int x)
{
  unsigned int x2;
  x2 = mul2(x);
  return (x ^ x2) ^ mul2(mul2(x2));
}

static unsigned int muld(unsigned int x)
{
  unsigned int x4;
  x4 = mul2(mul2(x));
  return (x ^ x4) ^ mul2(x4);
}

static unsigned int mule(unsigned int x)
{
  unsigned int x2;
  unsigned int x4;
  x2 = mul2(x);
  x4 = mul2(x2);
  return (x2 ^ x4) ^ mul2(x4);
}

unsigned int br_aes_big_keysched_inv(uint32_t *skey, const void *key, size_t key_len)
{
  unsigned int num_rounds;
  int i;
  int m;
  num_rounds = br_aes_keysched(skey, key, key_len);
  m = (int) (num_rounds << 2);
  for (i = 4; i < m; i++)
  {
    uint32_t p;
    unsigned int p0;
    unsigned int p1;
    unsigned int p2;
    unsigned int p3;
    uint32_t q0;
    uint32_t q1;
    uint32_t q2;
    uint32_t q3;
    p = skey[i];
    p0 = p >> 24;
    p1 = (p >> 16) & 0xFF;
    p2 = (p >> 8) & 0xFF;
    p3 = p & 0xFF;
    q0 = ((mule(p0) ^ mulb(p1)) ^ muld(p2)) ^ mul9(p3);
    q1 = ((mul9(p0) ^ mule(p1)) ^ mulb(p2)) ^ muld(p3);
    q2 = ((muld(p0) ^ mul9(p1)) ^ mule(p2)) ^ mulb(p3);
    q3 = ((mulb(p0) ^ muld(p1)) ^ mul9(p2)) ^ mule(p3);
    skey[i] = (((q0 << 24) | (q1 << 16)) | (q2 << 8)) | q3;
  }

  return num_rounds;
}

