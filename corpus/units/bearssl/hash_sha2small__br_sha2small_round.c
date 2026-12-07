typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_range_dec32be(uint32_t *v, size_t num, const void *src);
static const uint32_t K[64] = {0x428A2F98, 0x71374491, 0xB5C0FBCF, 0xE9B5DBA5, 0x3956C25B, 0x59F111F1, 0x923F82A4, 0xAB1C5ED5, 0xD807AA98, 0x12835B01, 0x243185BE, 0x550C7DC3, 0x72BE5D74, 0x80DEB1FE, 0x9BDC06A7, 0xC19BF174, 0xE49B69C1, 0xEFBE4786, 0x0FC19DC6, 0x240CA1CC, 0x2DE92C6F, 0x4A7484AA, 0x5CB0A9DC, 0x76F988DA, 0x983E5152, 0xA831C66D, 0xB00327C8, 0xBF597FC7, 0xC6E00BF3, 0xD5A79147, 0x06CA6351, 0x14292967, 0x27B70A85, 0x2E1B2138, 0x4D2C6DFC, 0x53380D13, 0x650A7354, 0x766A0ABB, 0x81C2C92E, 0x92722C85, 0xA2BFE8A1, 0xA81A664B, 0xC24B8B70, 0xC76C51A3, 0xD192E819, 0xD6990624, 0xF40E3585, 0x106AA070, 0x19A4C116, 0x1E376C08, 0x2748774C, 0x34B0BCB5, 0x391C0CB3, 0x4ED8AA4A, 0x5B9CCA4F, 0x682E6FF3, 0x748F82EE, 0x78A5636F, 0x84C87814, 0x8CC70208, 0x90BEFFFA, 0xA4506CEB, 0xBEF9A3F7, 0xC67178F2};
void br_sha2small_round(const unsigned char *buf, uint32_t *val)
{
  int i;
  uint32_t a;
  uint32_t b;
  uint32_t c;
  uint32_t d;
  uint32_t e;
  uint32_t f;
  uint32_t g;
  uint32_t h;
  uint32_t w[64];
  br_range_dec32be(w, 16, buf);
  for (i = 16; i < 64; i++)
  {
    w[i] = ((((((((uint32_t) w[i - 2]) << (32 - 17)) | (((uint32_t) w[i - 2]) >> 17)) ^ ((((uint32_t) w[i - 2]) << (32 - 19)) | (((uint32_t) w[i - 2]) >> 19))) ^ ((uint32_t) (w[i - 2] >> 10))) + w[i - 7]) + ((((((uint32_t) w[i - 15]) << (32 - 7)) | (((uint32_t) w[i - 15]) >> 7)) ^ ((((uint32_t) w[i - 15]) << (32 - 18)) | (((uint32_t) w[i - 15]) >> 18))) ^ ((uint32_t) (w[i - 15] >> 3)))) + w[i - 16];
  }

  a = val[0];
  b = val[1];
  c = val[2];
  d = val[3];
  e = val[4];
  f = val[5];
  g = val[6];
  h = val[7];
  for (i = 0; i < 64; i += 8)
  {
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((h + ((((((uint32_t) e) << (32 - 6)) | (((uint32_t) e) >> 6)) ^ ((((uint32_t) e) << (32 - 11)) | (((uint32_t) e) >> 11))) ^ ((((uint32_t) e) << (32 - 25)) | (((uint32_t) e) >> 25)))) + (((f ^ g) & e) ^ g)) + K[i + 0]) + w[i + 0];
      T2 = ((((((uint32_t) a) << (32 - 2)) | (((uint32_t) a) >> 2)) ^ ((((uint32_t) a) << (32 - 13)) | (((uint32_t) a) >> 13))) ^ ((((uint32_t) a) << (32 - 22)) | (((uint32_t) a) >> 22))) + ((b & c) | ((b | c) & a));
      d += T1;
      h = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((g + ((((((uint32_t) d) << (32 - 6)) | (((uint32_t) d) >> 6)) ^ ((((uint32_t) d) << (32 - 11)) | (((uint32_t) d) >> 11))) ^ ((((uint32_t) d) << (32 - 25)) | (((uint32_t) d) >> 25)))) + (((e ^ f) & d) ^ f)) + K[i + 1]) + w[i + 1];
      T2 = ((((((uint32_t) h) << (32 - 2)) | (((uint32_t) h) >> 2)) ^ ((((uint32_t) h) << (32 - 13)) | (((uint32_t) h) >> 13))) ^ ((((uint32_t) h) << (32 - 22)) | (((uint32_t) h) >> 22))) + ((a & b) | ((a | b) & h));
      c += T1;
      g = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((f + ((((((uint32_t) c) << (32 - 6)) | (((uint32_t) c) >> 6)) ^ ((((uint32_t) c) << (32 - 11)) | (((uint32_t) c) >> 11))) ^ ((((uint32_t) c) << (32 - 25)) | (((uint32_t) c) >> 25)))) + (((d ^ e) & c) ^ e)) + K[i + 2]) + w[i + 2];
      T2 = ((((((uint32_t) g) << (32 - 2)) | (((uint32_t) g) >> 2)) ^ ((((uint32_t) g) << (32 - 13)) | (((uint32_t) g) >> 13))) ^ ((((uint32_t) g) << (32 - 22)) | (((uint32_t) g) >> 22))) + ((h & a) | ((h | a) & g));
      b += T1;
      f = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((e + ((((((uint32_t) b) << (32 - 6)) | (((uint32_t) b) >> 6)) ^ ((((uint32_t) b) << (32 - 11)) | (((uint32_t) b) >> 11))) ^ ((((uint32_t) b) << (32 - 25)) | (((uint32_t) b) >> 25)))) + (((c ^ d) & b) ^ d)) + K[i + 3]) + w[i + 3];
      T2 = ((((((uint32_t) f) << (32 - 2)) | (((uint32_t) f) >> 2)) ^ ((((uint32_t) f) << (32 - 13)) | (((uint32_t) f) >> 13))) ^ ((((uint32_t) f) << (32 - 22)) | (((uint32_t) f) >> 22))) + ((g & h) | ((g | h) & f));
      a += T1;
      e = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((d + ((((((uint32_t) a) << (32 - 6)) | (((uint32_t) a) >> 6)) ^ ((((uint32_t) a) << (32 - 11)) | (((uint32_t) a) >> 11))) ^ ((((uint32_t) a) << (32 - 25)) | (((uint32_t) a) >> 25)))) + (((b ^ c) & a) ^ c)) + K[i + 4]) + w[i + 4];
      T2 = ((((((uint32_t) e) << (32 - 2)) | (((uint32_t) e) >> 2)) ^ ((((uint32_t) e) << (32 - 13)) | (((uint32_t) e) >> 13))) ^ ((((uint32_t) e) << (32 - 22)) | (((uint32_t) e) >> 22))) + ((f & g) | ((f | g) & e));
      h += T1;
      d = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((c + ((((((uint32_t) h) << (32 - 6)) | (((uint32_t) h) >> 6)) ^ ((((uint32_t) h) << (32 - 11)) | (((uint32_t) h) >> 11))) ^ ((((uint32_t) h) << (32 - 25)) | (((uint32_t) h) >> 25)))) + (((a ^ b) & h) ^ b)) + K[i + 5]) + w[i + 5];
      T2 = ((((((uint32_t) d) << (32 - 2)) | (((uint32_t) d) >> 2)) ^ ((((uint32_t) d) << (32 - 13)) | (((uint32_t) d) >> 13))) ^ ((((uint32_t) d) << (32 - 22)) | (((uint32_t) d) >> 22))) + ((e & f) | ((e | f) & d));
      g += T1;
      c = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((b + ((((((uint32_t) g) << (32 - 6)) | (((uint32_t) g) >> 6)) ^ ((((uint32_t) g) << (32 - 11)) | (((uint32_t) g) >> 11))) ^ ((((uint32_t) g) << (32 - 25)) | (((uint32_t) g) >> 25)))) + (((h ^ a) & g) ^ a)) + K[i + 6]) + w[i + 6];
      T2 = ((((((uint32_t) c) << (32 - 2)) | (((uint32_t) c) >> 2)) ^ ((((uint32_t) c) << (32 - 13)) | (((uint32_t) c) >> 13))) ^ ((((uint32_t) c) << (32 - 22)) | (((uint32_t) c) >> 22))) + ((d & e) | ((d | e) & c));
      f += T1;
      b = T1 + T2;
    }
    while (0);
    do
    {
      uint32_t T1;
      uint32_t T2;
      T1 = (((a + ((((((uint32_t) f) << (32 - 6)) | (((uint32_t) f) >> 6)) ^ ((((uint32_t) f) << (32 - 11)) | (((uint32_t) f) >> 11))) ^ ((((uint32_t) f) << (32 - 25)) | (((uint32_t) f) >> 25)))) + (((g ^ h) & f) ^ h)) + K[i + 7]) + w[i + 7];
      T2 = ((((((uint32_t) b) << (32 - 2)) | (((uint32_t) b) >> 2)) ^ ((((uint32_t) b) << (32 - 13)) | (((uint32_t) b) >> 13))) ^ ((((uint32_t) b) << (32 - 22)) | (((uint32_t) b) >> 22))) + ((c & d) | ((c | d) & b));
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

