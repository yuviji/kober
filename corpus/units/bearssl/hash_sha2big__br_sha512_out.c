typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct br_hash_class_ br_hash_class;
struct br_hash_class_
{
  size_t context_size;
  uint32_t desc;
  void (*init)(const br_hash_class **ctx);
  void (*update)(const br_hash_class **ctx, const void *data, size_t len);
  void (*out)(const br_hash_class * const *ctx, void *dst);
  uint64_t (*state)(const br_hash_class * const *ctx, void *dst);
  void (*set_state)(const br_hash_class **ctx, const void *stb, uint64_t count);
};
typedef struct 
{
  const br_hash_class *vtable;
  unsigned char buf[128];
  uint64_t count;
  uint64_t val[8];
} br_sha384_context;
typedef br_sha384_context br_sha512_context;
inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

inline static void br_enc64be(void *dst, uint64_t x)
{
  unsigned char *buf;
  buf = dst;
  br_enc32be(buf, (uint32_t) (x >> 32));
  br_enc32be(buf + 4, (uint32_t) x);
}

void br_range_dec64be(uint64_t *v, size_t num, const void *src);
void br_range_enc64be(void *dst, const uint64_t *v, size_t num);
static const uint64_t K[80] = {0x428A2F98D728AE22, 0x7137449123EF65CD, 0xB5C0FBCFEC4D3B2F, 0xE9B5DBA58189DBBC, 0x3956C25BF348B538, 0x59F111F1B605D019, 0x923F82A4AF194F9B, 0xAB1C5ED5DA6D8118, 0xD807AA98A3030242, 0x12835B0145706FBE, 0x243185BE4EE4B28C, 0x550C7DC3D5FFB4E2, 0x72BE5D74F27B896F, 0x80DEB1FE3B1696B1, 0x9BDC06A725C71235, 0xC19BF174CF692694, 0xE49B69C19EF14AD2, 0xEFBE4786384F25E3, 0x0FC19DC68B8CD5B5, 0x240CA1CC77AC9C65, 0x2DE92C6F592B0275, 0x4A7484AA6EA6E483, 0x5CB0A9DCBD41FBD4, 0x76F988DA831153B5, 0x983E5152EE66DFAB, 0xA831C66D2DB43210, 0xB00327C898FB213F, 0xBF597FC7BEEF0EE4, 0xC6E00BF33DA88FC2, 0xD5A79147930AA725, 0x06CA6351E003826F, 0x142929670A0E6E70, 0x27B70A8546D22FFC, 0x2E1B21385C26C926, 0x4D2C6DFC5AC42AED, 0x53380D139D95B3DF, 0x650A73548BAF63DE, 0x766A0ABB3C77B2A8, 0x81C2C92E47EDAEE6, 0x92722C851482353B, 0xA2BFE8A14CF10364, 0xA81A664BBC423001, 0xC24B8B70D0F89791, 0xC76C51A30654BE30, 0xD192E819D6EF5218, 0xD69906245565A910, 0xF40E35855771202A, 0x106AA07032BBD1B8, 0x19A4C116B8D2D0C8, 0x1E376C085141AB53, 0x2748774CDF8EEB99, 0x34B0BCB5E19B48A8, 0x391C0CB3C5C95A63, 0x4ED8AA4AE3418ACB, 0x5B9CCA4F7763E373, 0x682E6FF3D6B2B8A3, 0x748F82EE5DEFB2FC, 0x78A5636F43172F60, 0x84C87814A1F0AB72, 0x8CC702081A6439EC, 0x90BEFFFA23631E28, 0xA4506CEBDE82BDE9, 0xBEF9A3F7B2C67915, 0xC67178F2E372532B, 0xCA273ECEEA26619C, 0xD186B8C721C0C207, 0xEADA7DD6CDE0EB1E, 0xF57D4F7FEE6ED178, 0x06F067AA72176FBA, 0x0A637DC5A2C898A6, 0x113F9804BEF90DAE, 0x1B710B35131C471B, 0x28DB77F523047D84, 0x32CAAB7B40C72493, 0x3C9EBE0A15C9BEBC, 0x431D67C49C100D4C, 0x4CC5D4BECB3E42B6, 0x597F299CFC657E2A, 0x5FCB6FAB3AD6FAEC, 0x6C44198C4A475817};
static void sha2big_round(const unsigned char *buf, uint64_t *val)
{
  int i;
  uint64_t a;
  uint64_t b;
  uint64_t c;
  uint64_t d;
  uint64_t e;
  uint64_t f;
  uint64_t g;
  uint64_t h;
  uint64_t w[80];
  br_range_dec64be(w, 16, buf);
  for (i = 16; i < 80; i++)
  {
    w[i] = ((((((((uint64_t) w[i - 2]) << (64 - 19)) | (((uint64_t) w[i - 2]) >> 19)) ^ ((((uint64_t) w[i - 2]) << (64 - 61)) | (((uint64_t) w[i - 2]) >> 61))) ^ ((uint64_t) (w[i - 2] >> 6))) + w[i - 7]) + ((((((uint64_t) w[i - 15]) << (64 - 1)) | (((uint64_t) w[i - 15]) >> 1)) ^ ((((uint64_t) w[i - 15]) << (64 - 8)) | (((uint64_t) w[i - 15]) >> 8))) ^ ((uint64_t) (w[i - 15] >> 7)))) + w[i - 16];
  }

  a = val[0];
  b = val[1];
  c = val[2];
  d = val[3];
  e = val[4];
  f = val[5];
  g = val[6];
  h = val[7];
  for (i = 0; i < 80; i += 8)
  {
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((h + ((((((uint64_t) e) << (64 - 14)) | (((uint64_t) e) >> 14)) ^ ((((uint64_t) e) << (64 - 18)) | (((uint64_t) e) >> 18))) ^ ((((uint64_t) e) << (64 - 41)) | (((uint64_t) e) >> 41)))) + (((f ^ g) & e) ^ g)) + K[i + 0]) + w[i + 0];
      T2 = ((((((uint64_t) a) << (64 - 28)) | (((uint64_t) a) >> 28)) ^ ((((uint64_t) a) << (64 - 34)) | (((uint64_t) a) >> 34))) ^ ((((uint64_t) a) << (64 - 39)) | (((uint64_t) a) >> 39))) + ((b & c) | ((b | c) & a));
      d += T1;
      h = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((g + ((((((uint64_t) d) << (64 - 14)) | (((uint64_t) d) >> 14)) ^ ((((uint64_t) d) << (64 - 18)) | (((uint64_t) d) >> 18))) ^ ((((uint64_t) d) << (64 - 41)) | (((uint64_t) d) >> 41)))) + (((e ^ f) & d) ^ f)) + K[i + 1]) + w[i + 1];
      T2 = ((((((uint64_t) h) << (64 - 28)) | (((uint64_t) h) >> 28)) ^ ((((uint64_t) h) << (64 - 34)) | (((uint64_t) h) >> 34))) ^ ((((uint64_t) h) << (64 - 39)) | (((uint64_t) h) >> 39))) + ((a & b) | ((a | b) & h));
      c += T1;
      g = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((f + ((((((uint64_t) c) << (64 - 14)) | (((uint64_t) c) >> 14)) ^ ((((uint64_t) c) << (64 - 18)) | (((uint64_t) c) >> 18))) ^ ((((uint64_t) c) << (64 - 41)) | (((uint64_t) c) >> 41)))) + (((d ^ e) & c) ^ e)) + K[i + 2]) + w[i + 2];
      T2 = ((((((uint64_t) g) << (64 - 28)) | (((uint64_t) g) >> 28)) ^ ((((uint64_t) g) << (64 - 34)) | (((uint64_t) g) >> 34))) ^ ((((uint64_t) g) << (64 - 39)) | (((uint64_t) g) >> 39))) + ((h & a) | ((h | a) & g));
      b += T1;
      f = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((e + ((((((uint64_t) b) << (64 - 14)) | (((uint64_t) b) >> 14)) ^ ((((uint64_t) b) << (64 - 18)) | (((uint64_t) b) >> 18))) ^ ((((uint64_t) b) << (64 - 41)) | (((uint64_t) b) >> 41)))) + (((c ^ d) & b) ^ d)) + K[i + 3]) + w[i + 3];
      T2 = ((((((uint64_t) f) << (64 - 28)) | (((uint64_t) f) >> 28)) ^ ((((uint64_t) f) << (64 - 34)) | (((uint64_t) f) >> 34))) ^ ((((uint64_t) f) << (64 - 39)) | (((uint64_t) f) >> 39))) + ((g & h) | ((g | h) & f));
      a += T1;
      e = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((d + ((((((uint64_t) a) << (64 - 14)) | (((uint64_t) a) >> 14)) ^ ((((uint64_t) a) << (64 - 18)) | (((uint64_t) a) >> 18))) ^ ((((uint64_t) a) << (64 - 41)) | (((uint64_t) a) >> 41)))) + (((b ^ c) & a) ^ c)) + K[i + 4]) + w[i + 4];
      T2 = ((((((uint64_t) e) << (64 - 28)) | (((uint64_t) e) >> 28)) ^ ((((uint64_t) e) << (64 - 34)) | (((uint64_t) e) >> 34))) ^ ((((uint64_t) e) << (64 - 39)) | (((uint64_t) e) >> 39))) + ((f & g) | ((f | g) & e));
      h += T1;
      d = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((c + ((((((uint64_t) h) << (64 - 14)) | (((uint64_t) h) >> 14)) ^ ((((uint64_t) h) << (64 - 18)) | (((uint64_t) h) >> 18))) ^ ((((uint64_t) h) << (64 - 41)) | (((uint64_t) h) >> 41)))) + (((a ^ b) & h) ^ b)) + K[i + 5]) + w[i + 5];
      T2 = ((((((uint64_t) d) << (64 - 28)) | (((uint64_t) d) >> 28)) ^ ((((uint64_t) d) << (64 - 34)) | (((uint64_t) d) >> 34))) ^ ((((uint64_t) d) << (64 - 39)) | (((uint64_t) d) >> 39))) + ((e & f) | ((e | f) & d));
      g += T1;
      c = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((b + ((((((uint64_t) g) << (64 - 14)) | (((uint64_t) g) >> 14)) ^ ((((uint64_t) g) << (64 - 18)) | (((uint64_t) g) >> 18))) ^ ((((uint64_t) g) << (64 - 41)) | (((uint64_t) g) >> 41)))) + (((h ^ a) & g) ^ a)) + K[i + 6]) + w[i + 6];
      T2 = ((((((uint64_t) c) << (64 - 28)) | (((uint64_t) c) >> 28)) ^ ((((uint64_t) c) << (64 - 34)) | (((uint64_t) c) >> 34))) ^ ((((uint64_t) c) << (64 - 39)) | (((uint64_t) c) >> 39))) + ((d & e) | ((d | e) & c));
      f += T1;
      b = T1 + T2;
    }
    while (0);
    do
    {
      uint64_t T1;
      uint64_t T2;
      T1 = (((a + ((((((uint64_t) f) << (64 - 14)) | (((uint64_t) f) >> 14)) ^ ((((uint64_t) f) << (64 - 18)) | (((uint64_t) f) >> 18))) ^ ((((uint64_t) f) << (64 - 41)) | (((uint64_t) f) >> 41)))) + (((g ^ h) & f) ^ h)) + K[i + 7]) + w[i + 7];
      T2 = ((((((uint64_t) b) << (64 - 28)) | (((uint64_t) b) >> 28)) ^ ((((uint64_t) b) << (64 - 34)) | (((uint64_t) b) >> 34))) ^ ((((uint64_t) b) << (64 - 39)) | (((uint64_t) b) >> 39))) + ((c & d) | ((c | d) & b));
      e += T1;
      a = T1 + T2;
    }
    while (0);
  }

  val[0] += a;
  val[1] += b;
  val[2] += c;
  val[3] += d;
  val[4] += e;
  val[5] += f;
  val[6] += g;
  val[7] += h;
}

static void sha2big_out(const br_sha384_context *cc, void *dst, int num)
{
  unsigned char buf[128];
  uint64_t val[8];
  size_t ptr;
  ptr = ((size_t) cc->count) & 127;
  memcpy(buf, cc->buf, ptr);
  memcpy(val, cc->val, sizeof(val));
  buf[ptr++] = 0x80;
  if (ptr > 112)
  {
    memset(buf + ptr, 0, 128 - ptr);
    sha2big_round(buf, val);
    memset(buf, 0, 112);
  }
  else
  {
    memset(buf + ptr, 0, 112 - ptr);
  }
  br_enc64be(buf + 112, cc->count >> 61);
  br_enc64be(buf + 120, cc->count << 3);
  sha2big_round(buf, val);
  br_range_enc64be(dst, val, num);
}

void br_sha512_out(const br_sha512_context *cc, void *dst)
{
  sha2big_out(cc, dst, 8);
}

