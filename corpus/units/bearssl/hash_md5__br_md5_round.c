typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_range_dec32le(uint32_t *v, size_t num, const void *src);
static const uint32_t K[64] = {0xD76AA478, 0xE8C7B756, 0x242070DB, 0xC1BDCEEE, 0xF57C0FAF, 0x4787C62A, 0xA8304613, 0xFD469501, 0x698098D8, 0x8B44F7AF, 0xFFFF5BB1, 0x895CD7BE, 0x6B901122, 0xFD987193, 0xA679438E, 0x49B40821, 0xF61E2562, 0xC040B340, 0x265E5A51, 0xE9B6C7AA, 0xD62F105D, 0x02441453, 0xD8A1E681, 0xE7D3FBC8, 0x21E1CDE6, 0xC33707D6, 0xF4D50D87, 0x455A14ED, 0xA9E3E905, 0xFCEFA3F8, 0x676F02D9, 0x8D2A4C8A, 0xFFFA3942, 0x8771F681, 0x6D9D6122, 0xFDE5380C, 0xA4BEEA44, 0x4BDECFA9, 0xF6BB4B60, 0xBEBFBC70, 0x289B7EC6, 0xEAA127FA, 0xD4EF3085, 0x04881D05, 0xD9D4D039, 0xE6DB99E5, 0x1FA27CF8, 0xC4AC5665, 0xF4292244, 0x432AFF97, 0xAB9423A7, 0xFC93A039, 0x655B59C3, 0x8F0CCC92, 0xFFEFF47D, 0x85845DD1, 0x6FA87E4F, 0xFE2CE6E0, 0xA3014314, 0x4E0811A1, 0xF7537E82, 0xBD3AF235, 0x2AD7D2BB, 0xEB86D391};
static const unsigned char MP[48] = {1, 6, 11, 0, 5, 10, 15, 4, 9, 14, 3, 8, 13, 2, 7, 12, 5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2, 0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9};
void br_md5_round(const unsigned char *buf, uint32_t *val)
{
  uint32_t m[16];
  uint32_t a;
  uint32_t b;
  uint32_t c;
  uint32_t d;
  int i;
  a = val[0];
  b = val[1];
  c = val[2];
  d = val[3];
  br_range_dec32le(m, 16, buf);
  for (i = 0; i < 16; i += 4)
  {
    a = b + (((((a + (((c ^ d) & b) ^ d)) + m[i + 0]) + K[i + 0]) << 7) | ((((a + (((c ^ d) & b) ^ d)) + m[i + 0]) + K[i + 0]) >> (32 - 7)));
    d = a + (((((d + (((b ^ c) & a) ^ c)) + m[i + 1]) + K[i + 1]) << 12) | ((((d + (((b ^ c) & a) ^ c)) + m[i + 1]) + K[i + 1]) >> (32 - 12)));
    c = d + (((((c + (((a ^ b) & d) ^ b)) + m[i + 2]) + K[i + 2]) << 17) | ((((c + (((a ^ b) & d) ^ b)) + m[i + 2]) + K[i + 2]) >> (32 - 17)));
    b = c + (((((b + (((d ^ a) & c) ^ a)) + m[i + 3]) + K[i + 3]) << 22) | ((((b + (((d ^ a) & c) ^ a)) + m[i + 3]) + K[i + 3]) >> (32 - 22)));
  }

  for (i = 16; i < 32; i += 4)
  {
    a = b + (((((a + (((c ^ b) & d) ^ c)) + m[MP[i - 16]]) + K[i + 0]) << 5) | ((((a + (((c ^ b) & d) ^ c)) + m[MP[i - 16]]) + K[i + 0]) >> (32 - 5)));
    d = a + (((((d + (((b ^ a) & c) ^ b)) + m[MP[i - 15]]) + K[i + 1]) << 9) | ((((d + (((b ^ a) & c) ^ b)) + m[MP[i - 15]]) + K[i + 1]) >> (32 - 9)));
    c = d + (((((c + (((a ^ d) & b) ^ a)) + m[MP[i - 14]]) + K[i + 2]) << 14) | ((((c + (((a ^ d) & b) ^ a)) + m[MP[i - 14]]) + K[i + 2]) >> (32 - 14)));
    b = c + (((((b + (((d ^ c) & a) ^ d)) + m[MP[i - 13]]) + K[i + 3]) << 20) | ((((b + (((d ^ c) & a) ^ d)) + m[MP[i - 13]]) + K[i + 3]) >> (32 - 20)));
  }

  for (i = 32; i < 48; i += 4)
  {
    a = b + (((((a + ((b ^ c) ^ d)) + m[MP[i - 16]]) + K[i + 0]) << 4) | ((((a + ((b ^ c) ^ d)) + m[MP[i - 16]]) + K[i + 0]) >> (32 - 4)));
    d = a + (((((d + ((a ^ b) ^ c)) + m[MP[i - 15]]) + K[i + 1]) << 11) | ((((d + ((a ^ b) ^ c)) + m[MP[i - 15]]) + K[i + 1]) >> (32 - 11)));
    c = d + (((((c + ((d ^ a) ^ b)) + m[MP[i - 14]]) + K[i + 2]) << 16) | ((((c + ((d ^ a) ^ b)) + m[MP[i - 14]]) + K[i + 2]) >> (32 - 16)));
    b = c + (((((b + ((c ^ d) ^ a)) + m[MP[i - 13]]) + K[i + 3]) << 23) | ((((b + ((c ^ d) ^ a)) + m[MP[i - 13]]) + K[i + 3]) >> (32 - 23)));
  }

  for (i = 48; i < 64; i += 4)
  {
    a = b + (((((a + (c ^ (b | (~d)))) + m[MP[i - 16]]) + K[i + 0]) << 6) | ((((a + (c ^ (b | (~d)))) + m[MP[i - 16]]) + K[i + 0]) >> (32 - 6)));
    d = a + (((((d + (b ^ (a | (~c)))) + m[MP[i - 15]]) + K[i + 1]) << 10) | ((((d + (b ^ (a | (~c)))) + m[MP[i - 15]]) + K[i + 1]) >> (32 - 10)));
    c = d + (((((c + (a ^ (d | (~b)))) + m[MP[i - 14]]) + K[i + 2]) << 15) | ((((c + (a ^ (d | (~b)))) + m[MP[i - 14]]) + K[i + 2]) >> (32 - 15)));
    b = c + (((((b + (d ^ (c | (~a)))) + m[MP[i - 13]]) + K[i + 3]) << 21) | ((((b + (d ^ (c | (~a)))) + m[MP[i - 13]]) + K[i + 3]) >> (32 - 21)));
  }

  val[0] += a;
  val[1] += b;
  val[2] += c;
  val[3] += d;
}

