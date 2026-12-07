typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef int int32_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t NEQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return (q | (-q)) >> 31;
}

void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
static uint32_t be8_to_le13(uint32_t *dst, const unsigned char *src, size_t len)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    acc |= ((uint32_t) src[len]) << acc_len;
    acc_len += 8;
    if (acc_len >= 13)
    {
      *(dst++) = acc & 0x1FFF;
      acc >>= 13;
      acc_len -= 13;
    }
  }

  return acc;
}

static void le13_to_be8(unsigned char *dst, size_t len, const uint32_t *src)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    if (acc_len < 8)
    {
      acc |= (*(src++)) << acc_len;
      acc_len += 13;
    }
    dst[len] = (unsigned char) acc;
    acc >>= 8;
    acc_len -= 8;
  }

}

inline static uint32_t norm13(uint32_t *d, const uint32_t *w, size_t len)
{
  size_t u;
  uint32_t cc;
  cc = 0;
  for (u = 0; u < len; u++)
  {
    int32_t z;
    z = w[u] + cc;
    d[u] = z & 0x1FFF;
    cc = (*((int32_t *) (&z))) >> 13;
  }

  return cc;
}

static void mul20(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[39];
  t[0] = ((uint32_t) a[0]) * ((uint32_t) b[0]);
  t[1] = (((uint32_t) a[0]) * ((uint32_t) b[1])) + (((uint32_t) a[1]) * ((uint32_t) b[0]));
  t[2] = ((((uint32_t) a[0]) * ((uint32_t) b[2])) + (((uint32_t) a[1]) * ((uint32_t) b[1]))) + (((uint32_t) a[2]) * ((uint32_t) b[0]));
  t[3] = (((((uint32_t) a[0]) * ((uint32_t) b[3])) + (((uint32_t) a[1]) * ((uint32_t) b[2]))) + (((uint32_t) a[2]) * ((uint32_t) b[1]))) + (((uint32_t) a[3]) * ((uint32_t) b[0]));
  t[4] = ((((((uint32_t) a[0]) * ((uint32_t) b[4])) + (((uint32_t) a[1]) * ((uint32_t) b[3]))) + (((uint32_t) a[2]) * ((uint32_t) b[2]))) + (((uint32_t) a[3]) * ((uint32_t) b[1]))) + (((uint32_t) a[4]) * ((uint32_t) b[0]));
  t[5] = (((((((uint32_t) a[0]) * ((uint32_t) b[5])) + (((uint32_t) a[1]) * ((uint32_t) b[4]))) + (((uint32_t) a[2]) * ((uint32_t) b[3]))) + (((uint32_t) a[3]) * ((uint32_t) b[2]))) + (((uint32_t) a[4]) * ((uint32_t) b[1]))) + (((uint32_t) a[5]) * ((uint32_t) b[0]));
  t[6] = ((((((((uint32_t) a[0]) * ((uint32_t) b[6])) + (((uint32_t) a[1]) * ((uint32_t) b[5]))) + (((uint32_t) a[2]) * ((uint32_t) b[4]))) + (((uint32_t) a[3]) * ((uint32_t) b[3]))) + (((uint32_t) a[4]) * ((uint32_t) b[2]))) + (((uint32_t) a[5]) * ((uint32_t) b[1]))) + (((uint32_t) a[6]) * ((uint32_t) b[0]));
  t[7] = (((((((((uint32_t) a[0]) * ((uint32_t) b[7])) + (((uint32_t) a[1]) * ((uint32_t) b[6]))) + (((uint32_t) a[2]) * ((uint32_t) b[5]))) + (((uint32_t) a[3]) * ((uint32_t) b[4]))) + (((uint32_t) a[4]) * ((uint32_t) b[3]))) + (((uint32_t) a[5]) * ((uint32_t) b[2]))) + (((uint32_t) a[6]) * ((uint32_t) b[1]))) + (((uint32_t) a[7]) * ((uint32_t) b[0]));
  t[8] = ((((((((((uint32_t) a[0]) * ((uint32_t) b[8])) + (((uint32_t) a[1]) * ((uint32_t) b[7]))) + (((uint32_t) a[2]) * ((uint32_t) b[6]))) + (((uint32_t) a[3]) * ((uint32_t) b[5]))) + (((uint32_t) a[4]) * ((uint32_t) b[4]))) + (((uint32_t) a[5]) * ((uint32_t) b[3]))) + (((uint32_t) a[6]) * ((uint32_t) b[2]))) + (((uint32_t) a[7]) * ((uint32_t) b[1]))) + (((uint32_t) a[8]) * ((uint32_t) b[0]));
  t[9] = (((((((((((uint32_t) a[0]) * ((uint32_t) b[9])) + (((uint32_t) a[1]) * ((uint32_t) b[8]))) + (((uint32_t) a[2]) * ((uint32_t) b[7]))) + (((uint32_t) a[3]) * ((uint32_t) b[6]))) + (((uint32_t) a[4]) * ((uint32_t) b[5]))) + (((uint32_t) a[5]) * ((uint32_t) b[4]))) + (((uint32_t) a[6]) * ((uint32_t) b[3]))) + (((uint32_t) a[7]) * ((uint32_t) b[2]))) + (((uint32_t) a[8]) * ((uint32_t) b[1]))) + (((uint32_t) a[9]) * ((uint32_t) b[0]));
  t[10] = ((((((((((((uint32_t) a[0]) * ((uint32_t) b[10])) + (((uint32_t) a[1]) * ((uint32_t) b[9]))) + (((uint32_t) a[2]) * ((uint32_t) b[8]))) + (((uint32_t) a[3]) * ((uint32_t) b[7]))) + (((uint32_t) a[4]) * ((uint32_t) b[6]))) + (((uint32_t) a[5]) * ((uint32_t) b[5]))) + (((uint32_t) a[6]) * ((uint32_t) b[4]))) + (((uint32_t) a[7]) * ((uint32_t) b[3]))) + (((uint32_t) a[8]) * ((uint32_t) b[2]))) + (((uint32_t) a[9]) * ((uint32_t) b[1]))) + (((uint32_t) a[10]) * ((uint32_t) b[0]));
  t[11] = (((((((((((((uint32_t) a[0]) * ((uint32_t) b[11])) + (((uint32_t) a[1]) * ((uint32_t) b[10]))) + (((uint32_t) a[2]) * ((uint32_t) b[9]))) + (((uint32_t) a[3]) * ((uint32_t) b[8]))) + (((uint32_t) a[4]) * ((uint32_t) b[7]))) + (((uint32_t) a[5]) * ((uint32_t) b[6]))) + (((uint32_t) a[6]) * ((uint32_t) b[5]))) + (((uint32_t) a[7]) * ((uint32_t) b[4]))) + (((uint32_t) a[8]) * ((uint32_t) b[3]))) + (((uint32_t) a[9]) * ((uint32_t) b[2]))) + (((uint32_t) a[10]) * ((uint32_t) b[1]))) + (((uint32_t) a[11]) * ((uint32_t) b[0]));
  t[12] = ((((((((((((((uint32_t) a[0]) * ((uint32_t) b[12])) + (((uint32_t) a[1]) * ((uint32_t) b[11]))) + (((uint32_t) a[2]) * ((uint32_t) b[10]))) + (((uint32_t) a[3]) * ((uint32_t) b[9]))) + (((uint32_t) a[4]) * ((uint32_t) b[8]))) + (((uint32_t) a[5]) * ((uint32_t) b[7]))) + (((uint32_t) a[6]) * ((uint32_t) b[6]))) + (((uint32_t) a[7]) * ((uint32_t) b[5]))) + (((uint32_t) a[8]) * ((uint32_t) b[4]))) + (((uint32_t) a[9]) * ((uint32_t) b[3]))) + (((uint32_t) a[10]) * ((uint32_t) b[2]))) + (((uint32_t) a[11]) * ((uint32_t) b[1]))) + (((uint32_t) a[12]) * ((uint32_t) b[0]));
  t[13] = (((((((((((((((uint32_t) a[0]) * ((uint32_t) b[13])) + (((uint32_t) a[1]) * ((uint32_t) b[12]))) + (((uint32_t) a[2]) * ((uint32_t) b[11]))) + (((uint32_t) a[3]) * ((uint32_t) b[10]))) + (((uint32_t) a[4]) * ((uint32_t) b[9]))) + (((uint32_t) a[5]) * ((uint32_t) b[8]))) + (((uint32_t) a[6]) * ((uint32_t) b[7]))) + (((uint32_t) a[7]) * ((uint32_t) b[6]))) + (((uint32_t) a[8]) * ((uint32_t) b[5]))) + (((uint32_t) a[9]) * ((uint32_t) b[4]))) + (((uint32_t) a[10]) * ((uint32_t) b[3]))) + (((uint32_t) a[11]) * ((uint32_t) b[2]))) + (((uint32_t) a[12]) * ((uint32_t) b[1]))) + (((uint32_t) a[13]) * ((uint32_t) b[0]));
  t[14] = ((((((((((((((((uint32_t) a[0]) * ((uint32_t) b[14])) + (((uint32_t) a[1]) * ((uint32_t) b[13]))) + (((uint32_t) a[2]) * ((uint32_t) b[12]))) + (((uint32_t) a[3]) * ((uint32_t) b[11]))) + (((uint32_t) a[4]) * ((uint32_t) b[10]))) + (((uint32_t) a[5]) * ((uint32_t) b[9]))) + (((uint32_t) a[6]) * ((uint32_t) b[8]))) + (((uint32_t) a[7]) * ((uint32_t) b[7]))) + (((uint32_t) a[8]) * ((uint32_t) b[6]))) + (((uint32_t) a[9]) * ((uint32_t) b[5]))) + (((uint32_t) a[10]) * ((uint32_t) b[4]))) + (((uint32_t) a[11]) * ((uint32_t) b[3]))) + (((uint32_t) a[12]) * ((uint32_t) b[2]))) + (((uint32_t) a[13]) * ((uint32_t) b[1]))) + (((uint32_t) a[14]) * ((uint32_t) b[0]));
  t[15] = (((((((((((((((((uint32_t) a[0]) * ((uint32_t) b[15])) + (((uint32_t) a[1]) * ((uint32_t) b[14]))) + (((uint32_t) a[2]) * ((uint32_t) b[13]))) + (((uint32_t) a[3]) * ((uint32_t) b[12]))) + (((uint32_t) a[4]) * ((uint32_t) b[11]))) + (((uint32_t) a[5]) * ((uint32_t) b[10]))) + (((uint32_t) a[6]) * ((uint32_t) b[9]))) + (((uint32_t) a[7]) * ((uint32_t) b[8]))) + (((uint32_t) a[8]) * ((uint32_t) b[7]))) + (((uint32_t) a[9]) * ((uint32_t) b[6]))) + (((uint32_t) a[10]) * ((uint32_t) b[5]))) + (((uint32_t) a[11]) * ((uint32_t) b[4]))) + (((uint32_t) a[12]) * ((uint32_t) b[3]))) + (((uint32_t) a[13]) * ((uint32_t) b[2]))) + (((uint32_t) a[14]) * ((uint32_t) b[1]))) + (((uint32_t) a[15]) * ((uint32_t) b[0]));
  t[16] = ((((((((((((((((((uint32_t) a[0]) * ((uint32_t) b[16])) + (((uint32_t) a[1]) * ((uint32_t) b[15]))) + (((uint32_t) a[2]) * ((uint32_t) b[14]))) + (((uint32_t) a[3]) * ((uint32_t) b[13]))) + (((uint32_t) a[4]) * ((uint32_t) b[12]))) + (((uint32_t) a[5]) * ((uint32_t) b[11]))) + (((uint32_t) a[6]) * ((uint32_t) b[10]))) + (((uint32_t) a[7]) * ((uint32_t) b[9]))) + (((uint32_t) a[8]) * ((uint32_t) b[8]))) + (((uint32_t) a[9]) * ((uint32_t) b[7]))) + (((uint32_t) a[10]) * ((uint32_t) b[6]))) + (((uint32_t) a[11]) * ((uint32_t) b[5]))) + (((uint32_t) a[12]) * ((uint32_t) b[4]))) + (((uint32_t) a[13]) * ((uint32_t) b[3]))) + (((uint32_t) a[14]) * ((uint32_t) b[2]))) + (((uint32_t) a[15]) * ((uint32_t) b[1]))) + (((uint32_t) a[16]) * ((uint32_t) b[0]));
  t[17] = (((((((((((((((((((uint32_t) a[0]) * ((uint32_t) b[17])) + (((uint32_t) a[1]) * ((uint32_t) b[16]))) + (((uint32_t) a[2]) * ((uint32_t) b[15]))) + (((uint32_t) a[3]) * ((uint32_t) b[14]))) + (((uint32_t) a[4]) * ((uint32_t) b[13]))) + (((uint32_t) a[5]) * ((uint32_t) b[12]))) + (((uint32_t) a[6]) * ((uint32_t) b[11]))) + (((uint32_t) a[7]) * ((uint32_t) b[10]))) + (((uint32_t) a[8]) * ((uint32_t) b[9]))) + (((uint32_t) a[9]) * ((uint32_t) b[8]))) + (((uint32_t) a[10]) * ((uint32_t) b[7]))) + (((uint32_t) a[11]) * ((uint32_t) b[6]))) + (((uint32_t) a[12]) * ((uint32_t) b[5]))) + (((uint32_t) a[13]) * ((uint32_t) b[4]))) + (((uint32_t) a[14]) * ((uint32_t) b[3]))) + (((uint32_t) a[15]) * ((uint32_t) b[2]))) + (((uint32_t) a[16]) * ((uint32_t) b[1]))) + (((uint32_t) a[17]) * ((uint32_t) b[0]));
  t[18] = ((((((((((((((((((((uint32_t) a[0]) * ((uint32_t) b[18])) + (((uint32_t) a[1]) * ((uint32_t) b[17]))) + (((uint32_t) a[2]) * ((uint32_t) b[16]))) + (((uint32_t) a[3]) * ((uint32_t) b[15]))) + (((uint32_t) a[4]) * ((uint32_t) b[14]))) + (((uint32_t) a[5]) * ((uint32_t) b[13]))) + (((uint32_t) a[6]) * ((uint32_t) b[12]))) + (((uint32_t) a[7]) * ((uint32_t) b[11]))) + (((uint32_t) a[8]) * ((uint32_t) b[10]))) + (((uint32_t) a[9]) * ((uint32_t) b[9]))) + (((uint32_t) a[10]) * ((uint32_t) b[8]))) + (((uint32_t) a[11]) * ((uint32_t) b[7]))) + (((uint32_t) a[12]) * ((uint32_t) b[6]))) + (((uint32_t) a[13]) * ((uint32_t) b[5]))) + (((uint32_t) a[14]) * ((uint32_t) b[4]))) + (((uint32_t) a[15]) * ((uint32_t) b[3]))) + (((uint32_t) a[16]) * ((uint32_t) b[2]))) + (((uint32_t) a[17]) * ((uint32_t) b[1]))) + (((uint32_t) a[18]) * ((uint32_t) b[0]));
  t[19] = (((((((((((((((((((((uint32_t) a[0]) * ((uint32_t) b[19])) + (((uint32_t) a[1]) * ((uint32_t) b[18]))) + (((uint32_t) a[2]) * ((uint32_t) b[17]))) + (((uint32_t) a[3]) * ((uint32_t) b[16]))) + (((uint32_t) a[4]) * ((uint32_t) b[15]))) + (((uint32_t) a[5]) * ((uint32_t) b[14]))) + (((uint32_t) a[6]) * ((uint32_t) b[13]))) + (((uint32_t) a[7]) * ((uint32_t) b[12]))) + (((uint32_t) a[8]) * ((uint32_t) b[11]))) + (((uint32_t) a[9]) * ((uint32_t) b[10]))) + (((uint32_t) a[10]) * ((uint32_t) b[9]))) + (((uint32_t) a[11]) * ((uint32_t) b[8]))) + (((uint32_t) a[12]) * ((uint32_t) b[7]))) + (((uint32_t) a[13]) * ((uint32_t) b[6]))) + (((uint32_t) a[14]) * ((uint32_t) b[5]))) + (((uint32_t) a[15]) * ((uint32_t) b[4]))) + (((uint32_t) a[16]) * ((uint32_t) b[3]))) + (((uint32_t) a[17]) * ((uint32_t) b[2]))) + (((uint32_t) a[18]) * ((uint32_t) b[1]))) + (((uint32_t) a[19]) * ((uint32_t) b[0]));
  t[20] = ((((((((((((((((((((uint32_t) a[1]) * ((uint32_t) b[19])) + (((uint32_t) a[2]) * ((uint32_t) b[18]))) + (((uint32_t) a[3]) * ((uint32_t) b[17]))) + (((uint32_t) a[4]) * ((uint32_t) b[16]))) + (((uint32_t) a[5]) * ((uint32_t) b[15]))) + (((uint32_t) a[6]) * ((uint32_t) b[14]))) + (((uint32_t) a[7]) * ((uint32_t) b[13]))) + (((uint32_t) a[8]) * ((uint32_t) b[12]))) + (((uint32_t) a[9]) * ((uint32_t) b[11]))) + (((uint32_t) a[10]) * ((uint32_t) b[10]))) + (((uint32_t) a[11]) * ((uint32_t) b[9]))) + (((uint32_t) a[12]) * ((uint32_t) b[8]))) + (((uint32_t) a[13]) * ((uint32_t) b[7]))) + (((uint32_t) a[14]) * ((uint32_t) b[6]))) + (((uint32_t) a[15]) * ((uint32_t) b[5]))) + (((uint32_t) a[16]) * ((uint32_t) b[4]))) + (((uint32_t) a[17]) * ((uint32_t) b[3]))) + (((uint32_t) a[18]) * ((uint32_t) b[2]))) + (((uint32_t) a[19]) * ((uint32_t) b[1]));
  t[21] = (((((((((((((((((((uint32_t) a[2]) * ((uint32_t) b[19])) + (((uint32_t) a[3]) * ((uint32_t) b[18]))) + (((uint32_t) a[4]) * ((uint32_t) b[17]))) + (((uint32_t) a[5]) * ((uint32_t) b[16]))) + (((uint32_t) a[6]) * ((uint32_t) b[15]))) + (((uint32_t) a[7]) * ((uint32_t) b[14]))) + (((uint32_t) a[8]) * ((uint32_t) b[13]))) + (((uint32_t) a[9]) * ((uint32_t) b[12]))) + (((uint32_t) a[10]) * ((uint32_t) b[11]))) + (((uint32_t) a[11]) * ((uint32_t) b[10]))) + (((uint32_t) a[12]) * ((uint32_t) b[9]))) + (((uint32_t) a[13]) * ((uint32_t) b[8]))) + (((uint32_t) a[14]) * ((uint32_t) b[7]))) + (((uint32_t) a[15]) * ((uint32_t) b[6]))) + (((uint32_t) a[16]) * ((uint32_t) b[5]))) + (((uint32_t) a[17]) * ((uint32_t) b[4]))) + (((uint32_t) a[18]) * ((uint32_t) b[3]))) + (((uint32_t) a[19]) * ((uint32_t) b[2]));
  t[22] = ((((((((((((((((((uint32_t) a[3]) * ((uint32_t) b[19])) + (((uint32_t) a[4]) * ((uint32_t) b[18]))) + (((uint32_t) a[5]) * ((uint32_t) b[17]))) + (((uint32_t) a[6]) * ((uint32_t) b[16]))) + (((uint32_t) a[7]) * ((uint32_t) b[15]))) + (((uint32_t) a[8]) * ((uint32_t) b[14]))) + (((uint32_t) a[9]) * ((uint32_t) b[13]))) + (((uint32_t) a[10]) * ((uint32_t) b[12]))) + (((uint32_t) a[11]) * ((uint32_t) b[11]))) + (((uint32_t) a[12]) * ((uint32_t) b[10]))) + (((uint32_t) a[13]) * ((uint32_t) b[9]))) + (((uint32_t) a[14]) * ((uint32_t) b[8]))) + (((uint32_t) a[15]) * ((uint32_t) b[7]))) + (((uint32_t) a[16]) * ((uint32_t) b[6]))) + (((uint32_t) a[17]) * ((uint32_t) b[5]))) + (((uint32_t) a[18]) * ((uint32_t) b[4]))) + (((uint32_t) a[19]) * ((uint32_t) b[3]));
  t[23] = (((((((((((((((((uint32_t) a[4]) * ((uint32_t) b[19])) + (((uint32_t) a[5]) * ((uint32_t) b[18]))) + (((uint32_t) a[6]) * ((uint32_t) b[17]))) + (((uint32_t) a[7]) * ((uint32_t) b[16]))) + (((uint32_t) a[8]) * ((uint32_t) b[15]))) + (((uint32_t) a[9]) * ((uint32_t) b[14]))) + (((uint32_t) a[10]) * ((uint32_t) b[13]))) + (((uint32_t) a[11]) * ((uint32_t) b[12]))) + (((uint32_t) a[12]) * ((uint32_t) b[11]))) + (((uint32_t) a[13]) * ((uint32_t) b[10]))) + (((uint32_t) a[14]) * ((uint32_t) b[9]))) + (((uint32_t) a[15]) * ((uint32_t) b[8]))) + (((uint32_t) a[16]) * ((uint32_t) b[7]))) + (((uint32_t) a[17]) * ((uint32_t) b[6]))) + (((uint32_t) a[18]) * ((uint32_t) b[5]))) + (((uint32_t) a[19]) * ((uint32_t) b[4]));
  t[24] = ((((((((((((((((uint32_t) a[5]) * ((uint32_t) b[19])) + (((uint32_t) a[6]) * ((uint32_t) b[18]))) + (((uint32_t) a[7]) * ((uint32_t) b[17]))) + (((uint32_t) a[8]) * ((uint32_t) b[16]))) + (((uint32_t) a[9]) * ((uint32_t) b[15]))) + (((uint32_t) a[10]) * ((uint32_t) b[14]))) + (((uint32_t) a[11]) * ((uint32_t) b[13]))) + (((uint32_t) a[12]) * ((uint32_t) b[12]))) + (((uint32_t) a[13]) * ((uint32_t) b[11]))) + (((uint32_t) a[14]) * ((uint32_t) b[10]))) + (((uint32_t) a[15]) * ((uint32_t) b[9]))) + (((uint32_t) a[16]) * ((uint32_t) b[8]))) + (((uint32_t) a[17]) * ((uint32_t) b[7]))) + (((uint32_t) a[18]) * ((uint32_t) b[6]))) + (((uint32_t) a[19]) * ((uint32_t) b[5]));
  t[25] = (((((((((((((((uint32_t) a[6]) * ((uint32_t) b[19])) + (((uint32_t) a[7]) * ((uint32_t) b[18]))) + (((uint32_t) a[8]) * ((uint32_t) b[17]))) + (((uint32_t) a[9]) * ((uint32_t) b[16]))) + (((uint32_t) a[10]) * ((uint32_t) b[15]))) + (((uint32_t) a[11]) * ((uint32_t) b[14]))) + (((uint32_t) a[12]) * ((uint32_t) b[13]))) + (((uint32_t) a[13]) * ((uint32_t) b[12]))) + (((uint32_t) a[14]) * ((uint32_t) b[11]))) + (((uint32_t) a[15]) * ((uint32_t) b[10]))) + (((uint32_t) a[16]) * ((uint32_t) b[9]))) + (((uint32_t) a[17]) * ((uint32_t) b[8]))) + (((uint32_t) a[18]) * ((uint32_t) b[7]))) + (((uint32_t) a[19]) * ((uint32_t) b[6]));
  t[26] = ((((((((((((((uint32_t) a[7]) * ((uint32_t) b[19])) + (((uint32_t) a[8]) * ((uint32_t) b[18]))) + (((uint32_t) a[9]) * ((uint32_t) b[17]))) + (((uint32_t) a[10]) * ((uint32_t) b[16]))) + (((uint32_t) a[11]) * ((uint32_t) b[15]))) + (((uint32_t) a[12]) * ((uint32_t) b[14]))) + (((uint32_t) a[13]) * ((uint32_t) b[13]))) + (((uint32_t) a[14]) * ((uint32_t) b[12]))) + (((uint32_t) a[15]) * ((uint32_t) b[11]))) + (((uint32_t) a[16]) * ((uint32_t) b[10]))) + (((uint32_t) a[17]) * ((uint32_t) b[9]))) + (((uint32_t) a[18]) * ((uint32_t) b[8]))) + (((uint32_t) a[19]) * ((uint32_t) b[7]));
  t[27] = (((((((((((((uint32_t) a[8]) * ((uint32_t) b[19])) + (((uint32_t) a[9]) * ((uint32_t) b[18]))) + (((uint32_t) a[10]) * ((uint32_t) b[17]))) + (((uint32_t) a[11]) * ((uint32_t) b[16]))) + (((uint32_t) a[12]) * ((uint32_t) b[15]))) + (((uint32_t) a[13]) * ((uint32_t) b[14]))) + (((uint32_t) a[14]) * ((uint32_t) b[13]))) + (((uint32_t) a[15]) * ((uint32_t) b[12]))) + (((uint32_t) a[16]) * ((uint32_t) b[11]))) + (((uint32_t) a[17]) * ((uint32_t) b[10]))) + (((uint32_t) a[18]) * ((uint32_t) b[9]))) + (((uint32_t) a[19]) * ((uint32_t) b[8]));
  t[28] = ((((((((((((uint32_t) a[9]) * ((uint32_t) b[19])) + (((uint32_t) a[10]) * ((uint32_t) b[18]))) + (((uint32_t) a[11]) * ((uint32_t) b[17]))) + (((uint32_t) a[12]) * ((uint32_t) b[16]))) + (((uint32_t) a[13]) * ((uint32_t) b[15]))) + (((uint32_t) a[14]) * ((uint32_t) b[14]))) + (((uint32_t) a[15]) * ((uint32_t) b[13]))) + (((uint32_t) a[16]) * ((uint32_t) b[12]))) + (((uint32_t) a[17]) * ((uint32_t) b[11]))) + (((uint32_t) a[18]) * ((uint32_t) b[10]))) + (((uint32_t) a[19]) * ((uint32_t) b[9]));
  t[29] = (((((((((((uint32_t) a[10]) * ((uint32_t) b[19])) + (((uint32_t) a[11]) * ((uint32_t) b[18]))) + (((uint32_t) a[12]) * ((uint32_t) b[17]))) + (((uint32_t) a[13]) * ((uint32_t) b[16]))) + (((uint32_t) a[14]) * ((uint32_t) b[15]))) + (((uint32_t) a[15]) * ((uint32_t) b[14]))) + (((uint32_t) a[16]) * ((uint32_t) b[13]))) + (((uint32_t) a[17]) * ((uint32_t) b[12]))) + (((uint32_t) a[18]) * ((uint32_t) b[11]))) + (((uint32_t) a[19]) * ((uint32_t) b[10]));
  t[30] = ((((((((((uint32_t) a[11]) * ((uint32_t) b[19])) + (((uint32_t) a[12]) * ((uint32_t) b[18]))) + (((uint32_t) a[13]) * ((uint32_t) b[17]))) + (((uint32_t) a[14]) * ((uint32_t) b[16]))) + (((uint32_t) a[15]) * ((uint32_t) b[15]))) + (((uint32_t) a[16]) * ((uint32_t) b[14]))) + (((uint32_t) a[17]) * ((uint32_t) b[13]))) + (((uint32_t) a[18]) * ((uint32_t) b[12]))) + (((uint32_t) a[19]) * ((uint32_t) b[11]));
  t[31] = (((((((((uint32_t) a[12]) * ((uint32_t) b[19])) + (((uint32_t) a[13]) * ((uint32_t) b[18]))) + (((uint32_t) a[14]) * ((uint32_t) b[17]))) + (((uint32_t) a[15]) * ((uint32_t) b[16]))) + (((uint32_t) a[16]) * ((uint32_t) b[15]))) + (((uint32_t) a[17]) * ((uint32_t) b[14]))) + (((uint32_t) a[18]) * ((uint32_t) b[13]))) + (((uint32_t) a[19]) * ((uint32_t) b[12]));
  t[32] = ((((((((uint32_t) a[13]) * ((uint32_t) b[19])) + (((uint32_t) a[14]) * ((uint32_t) b[18]))) + (((uint32_t) a[15]) * ((uint32_t) b[17]))) + (((uint32_t) a[16]) * ((uint32_t) b[16]))) + (((uint32_t) a[17]) * ((uint32_t) b[15]))) + (((uint32_t) a[18]) * ((uint32_t) b[14]))) + (((uint32_t) a[19]) * ((uint32_t) b[13]));
  t[33] = (((((((uint32_t) a[14]) * ((uint32_t) b[19])) + (((uint32_t) a[15]) * ((uint32_t) b[18]))) + (((uint32_t) a[16]) * ((uint32_t) b[17]))) + (((uint32_t) a[17]) * ((uint32_t) b[16]))) + (((uint32_t) a[18]) * ((uint32_t) b[15]))) + (((uint32_t) a[19]) * ((uint32_t) b[14]));
  t[34] = ((((((uint32_t) a[15]) * ((uint32_t) b[19])) + (((uint32_t) a[16]) * ((uint32_t) b[18]))) + (((uint32_t) a[17]) * ((uint32_t) b[17]))) + (((uint32_t) a[18]) * ((uint32_t) b[16]))) + (((uint32_t) a[19]) * ((uint32_t) b[15]));
  t[35] = (((((uint32_t) a[16]) * ((uint32_t) b[19])) + (((uint32_t) a[17]) * ((uint32_t) b[18]))) + (((uint32_t) a[18]) * ((uint32_t) b[17]))) + (((uint32_t) a[19]) * ((uint32_t) b[16]));
  t[36] = ((((uint32_t) a[17]) * ((uint32_t) b[19])) + (((uint32_t) a[18]) * ((uint32_t) b[18]))) + (((uint32_t) a[19]) * ((uint32_t) b[17]));
  t[37] = (((uint32_t) a[18]) * ((uint32_t) b[19])) + (((uint32_t) a[19]) * ((uint32_t) b[18]));
  t[38] = ((uint32_t) a[19]) * ((uint32_t) b[19]);
  d[39] = norm13(d, t, 39);
}

static void square20(uint32_t *d, const uint32_t *a)
{
  uint32_t t[39];
  t[0] = ((uint32_t) a[0]) * ((uint32_t) a[0]);
  t[1] = (((uint32_t) a[0]) * ((uint32_t) a[1])) << 1;
  t[2] = (((uint32_t) a[1]) * ((uint32_t) a[1])) + ((((uint32_t) a[0]) * ((uint32_t) a[2])) << 1);
  t[3] = ((((uint32_t) a[0]) * ((uint32_t) a[3])) + (((uint32_t) a[1]) * ((uint32_t) a[2]))) << 1;
  t[4] = (((uint32_t) a[2]) * ((uint32_t) a[2])) + (((((uint32_t) a[0]) * ((uint32_t) a[4])) + (((uint32_t) a[1]) * ((uint32_t) a[3]))) << 1);
  t[5] = (((((uint32_t) a[0]) * ((uint32_t) a[5])) + (((uint32_t) a[1]) * ((uint32_t) a[4]))) + (((uint32_t) a[2]) * ((uint32_t) a[3]))) << 1;
  t[6] = (((uint32_t) a[3]) * ((uint32_t) a[3])) + ((((((uint32_t) a[0]) * ((uint32_t) a[6])) + (((uint32_t) a[1]) * ((uint32_t) a[5]))) + (((uint32_t) a[2]) * ((uint32_t) a[4]))) << 1);
  t[7] = ((((((uint32_t) a[0]) * ((uint32_t) a[7])) + (((uint32_t) a[1]) * ((uint32_t) a[6]))) + (((uint32_t) a[2]) * ((uint32_t) a[5]))) + (((uint32_t) a[3]) * ((uint32_t) a[4]))) << 1;
  t[8] = (((uint32_t) a[4]) * ((uint32_t) a[4])) + (((((((uint32_t) a[0]) * ((uint32_t) a[8])) + (((uint32_t) a[1]) * ((uint32_t) a[7]))) + (((uint32_t) a[2]) * ((uint32_t) a[6]))) + (((uint32_t) a[3]) * ((uint32_t) a[5]))) << 1);
  t[9] = (((((((uint32_t) a[0]) * ((uint32_t) a[9])) + (((uint32_t) a[1]) * ((uint32_t) a[8]))) + (((uint32_t) a[2]) * ((uint32_t) a[7]))) + (((uint32_t) a[3]) * ((uint32_t) a[6]))) + (((uint32_t) a[4]) * ((uint32_t) a[5]))) << 1;
  t[10] = (((uint32_t) a[5]) * ((uint32_t) a[5])) + ((((((((uint32_t) a[0]) * ((uint32_t) a[10])) + (((uint32_t) a[1]) * ((uint32_t) a[9]))) + (((uint32_t) a[2]) * ((uint32_t) a[8]))) + (((uint32_t) a[3]) * ((uint32_t) a[7]))) + (((uint32_t) a[4]) * ((uint32_t) a[6]))) << 1);
  t[11] = ((((((((uint32_t) a[0]) * ((uint32_t) a[11])) + (((uint32_t) a[1]) * ((uint32_t) a[10]))) + (((uint32_t) a[2]) * ((uint32_t) a[9]))) + (((uint32_t) a[3]) * ((uint32_t) a[8]))) + (((uint32_t) a[4]) * ((uint32_t) a[7]))) + (((uint32_t) a[5]) * ((uint32_t) a[6]))) << 1;
  t[12] = (((uint32_t) a[6]) * ((uint32_t) a[6])) + (((((((((uint32_t) a[0]) * ((uint32_t) a[12])) + (((uint32_t) a[1]) * ((uint32_t) a[11]))) + (((uint32_t) a[2]) * ((uint32_t) a[10]))) + (((uint32_t) a[3]) * ((uint32_t) a[9]))) + (((uint32_t) a[4]) * ((uint32_t) a[8]))) + (((uint32_t) a[5]) * ((uint32_t) a[7]))) << 1);
  t[13] = (((((((((uint32_t) a[0]) * ((uint32_t) a[13])) + (((uint32_t) a[1]) * ((uint32_t) a[12]))) + (((uint32_t) a[2]) * ((uint32_t) a[11]))) + (((uint32_t) a[3]) * ((uint32_t) a[10]))) + (((uint32_t) a[4]) * ((uint32_t) a[9]))) + (((uint32_t) a[5]) * ((uint32_t) a[8]))) + (((uint32_t) a[6]) * ((uint32_t) a[7]))) << 1;
  t[14] = (((uint32_t) a[7]) * ((uint32_t) a[7])) + ((((((((((uint32_t) a[0]) * ((uint32_t) a[14])) + (((uint32_t) a[1]) * ((uint32_t) a[13]))) + (((uint32_t) a[2]) * ((uint32_t) a[12]))) + (((uint32_t) a[3]) * ((uint32_t) a[11]))) + (((uint32_t) a[4]) * ((uint32_t) a[10]))) + (((uint32_t) a[5]) * ((uint32_t) a[9]))) + (((uint32_t) a[6]) * ((uint32_t) a[8]))) << 1);
  t[15] = ((((((((((uint32_t) a[0]) * ((uint32_t) a[15])) + (((uint32_t) a[1]) * ((uint32_t) a[14]))) + (((uint32_t) a[2]) * ((uint32_t) a[13]))) + (((uint32_t) a[3]) * ((uint32_t) a[12]))) + (((uint32_t) a[4]) * ((uint32_t) a[11]))) + (((uint32_t) a[5]) * ((uint32_t) a[10]))) + (((uint32_t) a[6]) * ((uint32_t) a[9]))) + (((uint32_t) a[7]) * ((uint32_t) a[8]))) << 1;
  t[16] = (((uint32_t) a[8]) * ((uint32_t) a[8])) + (((((((((((uint32_t) a[0]) * ((uint32_t) a[16])) + (((uint32_t) a[1]) * ((uint32_t) a[15]))) + (((uint32_t) a[2]) * ((uint32_t) a[14]))) + (((uint32_t) a[3]) * ((uint32_t) a[13]))) + (((uint32_t) a[4]) * ((uint32_t) a[12]))) + (((uint32_t) a[5]) * ((uint32_t) a[11]))) + (((uint32_t) a[6]) * ((uint32_t) a[10]))) + (((uint32_t) a[7]) * ((uint32_t) a[9]))) << 1);
  t[17] = (((((((((((uint32_t) a[0]) * ((uint32_t) a[17])) + (((uint32_t) a[1]) * ((uint32_t) a[16]))) + (((uint32_t) a[2]) * ((uint32_t) a[15]))) + (((uint32_t) a[3]) * ((uint32_t) a[14]))) + (((uint32_t) a[4]) * ((uint32_t) a[13]))) + (((uint32_t) a[5]) * ((uint32_t) a[12]))) + (((uint32_t) a[6]) * ((uint32_t) a[11]))) + (((uint32_t) a[7]) * ((uint32_t) a[10]))) + (((uint32_t) a[8]) * ((uint32_t) a[9]))) << 1;
  t[18] = (((uint32_t) a[9]) * ((uint32_t) a[9])) + ((((((((((((uint32_t) a[0]) * ((uint32_t) a[18])) + (((uint32_t) a[1]) * ((uint32_t) a[17]))) + (((uint32_t) a[2]) * ((uint32_t) a[16]))) + (((uint32_t) a[3]) * ((uint32_t) a[15]))) + (((uint32_t) a[4]) * ((uint32_t) a[14]))) + (((uint32_t) a[5]) * ((uint32_t) a[13]))) + (((uint32_t) a[6]) * ((uint32_t) a[12]))) + (((uint32_t) a[7]) * ((uint32_t) a[11]))) + (((uint32_t) a[8]) * ((uint32_t) a[10]))) << 1);
  t[19] = ((((((((((((uint32_t) a[0]) * ((uint32_t) a[19])) + (((uint32_t) a[1]) * ((uint32_t) a[18]))) + (((uint32_t) a[2]) * ((uint32_t) a[17]))) + (((uint32_t) a[3]) * ((uint32_t) a[16]))) + (((uint32_t) a[4]) * ((uint32_t) a[15]))) + (((uint32_t) a[5]) * ((uint32_t) a[14]))) + (((uint32_t) a[6]) * ((uint32_t) a[13]))) + (((uint32_t) a[7]) * ((uint32_t) a[12]))) + (((uint32_t) a[8]) * ((uint32_t) a[11]))) + (((uint32_t) a[9]) * ((uint32_t) a[10]))) << 1;
  t[20] = (((uint32_t) a[10]) * ((uint32_t) a[10])) + ((((((((((((uint32_t) a[1]) * ((uint32_t) a[19])) + (((uint32_t) a[2]) * ((uint32_t) a[18]))) + (((uint32_t) a[3]) * ((uint32_t) a[17]))) + (((uint32_t) a[4]) * ((uint32_t) a[16]))) + (((uint32_t) a[5]) * ((uint32_t) a[15]))) + (((uint32_t) a[6]) * ((uint32_t) a[14]))) + (((uint32_t) a[7]) * ((uint32_t) a[13]))) + (((uint32_t) a[8]) * ((uint32_t) a[12]))) + (((uint32_t) a[9]) * ((uint32_t) a[11]))) << 1);
  t[21] = (((((((((((uint32_t) a[2]) * ((uint32_t) a[19])) + (((uint32_t) a[3]) * ((uint32_t) a[18]))) + (((uint32_t) a[4]) * ((uint32_t) a[17]))) + (((uint32_t) a[5]) * ((uint32_t) a[16]))) + (((uint32_t) a[6]) * ((uint32_t) a[15]))) + (((uint32_t) a[7]) * ((uint32_t) a[14]))) + (((uint32_t) a[8]) * ((uint32_t) a[13]))) + (((uint32_t) a[9]) * ((uint32_t) a[12]))) + (((uint32_t) a[10]) * ((uint32_t) a[11]))) << 1;
  t[22] = (((uint32_t) a[11]) * ((uint32_t) a[11])) + (((((((((((uint32_t) a[3]) * ((uint32_t) a[19])) + (((uint32_t) a[4]) * ((uint32_t) a[18]))) + (((uint32_t) a[5]) * ((uint32_t) a[17]))) + (((uint32_t) a[6]) * ((uint32_t) a[16]))) + (((uint32_t) a[7]) * ((uint32_t) a[15]))) + (((uint32_t) a[8]) * ((uint32_t) a[14]))) + (((uint32_t) a[9]) * ((uint32_t) a[13]))) + (((uint32_t) a[10]) * ((uint32_t) a[12]))) << 1);
  t[23] = ((((((((((uint32_t) a[4]) * ((uint32_t) a[19])) + (((uint32_t) a[5]) * ((uint32_t) a[18]))) + (((uint32_t) a[6]) * ((uint32_t) a[17]))) + (((uint32_t) a[7]) * ((uint32_t) a[16]))) + (((uint32_t) a[8]) * ((uint32_t) a[15]))) + (((uint32_t) a[9]) * ((uint32_t) a[14]))) + (((uint32_t) a[10]) * ((uint32_t) a[13]))) + (((uint32_t) a[11]) * ((uint32_t) a[12]))) << 1;
  t[24] = (((uint32_t) a[12]) * ((uint32_t) a[12])) + ((((((((((uint32_t) a[5]) * ((uint32_t) a[19])) + (((uint32_t) a[6]) * ((uint32_t) a[18]))) + (((uint32_t) a[7]) * ((uint32_t) a[17]))) + (((uint32_t) a[8]) * ((uint32_t) a[16]))) + (((uint32_t) a[9]) * ((uint32_t) a[15]))) + (((uint32_t) a[10]) * ((uint32_t) a[14]))) + (((uint32_t) a[11]) * ((uint32_t) a[13]))) << 1);
  t[25] = (((((((((uint32_t) a[6]) * ((uint32_t) a[19])) + (((uint32_t) a[7]) * ((uint32_t) a[18]))) + (((uint32_t) a[8]) * ((uint32_t) a[17]))) + (((uint32_t) a[9]) * ((uint32_t) a[16]))) + (((uint32_t) a[10]) * ((uint32_t) a[15]))) + (((uint32_t) a[11]) * ((uint32_t) a[14]))) + (((uint32_t) a[12]) * ((uint32_t) a[13]))) << 1;
  t[26] = (((uint32_t) a[13]) * ((uint32_t) a[13])) + (((((((((uint32_t) a[7]) * ((uint32_t) a[19])) + (((uint32_t) a[8]) * ((uint32_t) a[18]))) + (((uint32_t) a[9]) * ((uint32_t) a[17]))) + (((uint32_t) a[10]) * ((uint32_t) a[16]))) + (((uint32_t) a[11]) * ((uint32_t) a[15]))) + (((uint32_t) a[12]) * ((uint32_t) a[14]))) << 1);
  t[27] = ((((((((uint32_t) a[8]) * ((uint32_t) a[19])) + (((uint32_t) a[9]) * ((uint32_t) a[18]))) + (((uint32_t) a[10]) * ((uint32_t) a[17]))) + (((uint32_t) a[11]) * ((uint32_t) a[16]))) + (((uint32_t) a[12]) * ((uint32_t) a[15]))) + (((uint32_t) a[13]) * ((uint32_t) a[14]))) << 1;
  t[28] = (((uint32_t) a[14]) * ((uint32_t) a[14])) + ((((((((uint32_t) a[9]) * ((uint32_t) a[19])) + (((uint32_t) a[10]) * ((uint32_t) a[18]))) + (((uint32_t) a[11]) * ((uint32_t) a[17]))) + (((uint32_t) a[12]) * ((uint32_t) a[16]))) + (((uint32_t) a[13]) * ((uint32_t) a[15]))) << 1);
  t[29] = (((((((uint32_t) a[10]) * ((uint32_t) a[19])) + (((uint32_t) a[11]) * ((uint32_t) a[18]))) + (((uint32_t) a[12]) * ((uint32_t) a[17]))) + (((uint32_t) a[13]) * ((uint32_t) a[16]))) + (((uint32_t) a[14]) * ((uint32_t) a[15]))) << 1;
  t[30] = (((uint32_t) a[15]) * ((uint32_t) a[15])) + (((((((uint32_t) a[11]) * ((uint32_t) a[19])) + (((uint32_t) a[12]) * ((uint32_t) a[18]))) + (((uint32_t) a[13]) * ((uint32_t) a[17]))) + (((uint32_t) a[14]) * ((uint32_t) a[16]))) << 1);
  t[31] = ((((((uint32_t) a[12]) * ((uint32_t) a[19])) + (((uint32_t) a[13]) * ((uint32_t) a[18]))) + (((uint32_t) a[14]) * ((uint32_t) a[17]))) + (((uint32_t) a[15]) * ((uint32_t) a[16]))) << 1;
  t[32] = (((uint32_t) a[16]) * ((uint32_t) a[16])) + ((((((uint32_t) a[13]) * ((uint32_t) a[19])) + (((uint32_t) a[14]) * ((uint32_t) a[18]))) + (((uint32_t) a[15]) * ((uint32_t) a[17]))) << 1);
  t[33] = (((((uint32_t) a[14]) * ((uint32_t) a[19])) + (((uint32_t) a[15]) * ((uint32_t) a[18]))) + (((uint32_t) a[16]) * ((uint32_t) a[17]))) << 1;
  t[34] = (((uint32_t) a[17]) * ((uint32_t) a[17])) + (((((uint32_t) a[15]) * ((uint32_t) a[19])) + (((uint32_t) a[16]) * ((uint32_t) a[18]))) << 1);
  t[35] = ((((uint32_t) a[16]) * ((uint32_t) a[19])) + (((uint32_t) a[17]) * ((uint32_t) a[18]))) << 1;
  t[36] = (((uint32_t) a[18]) * ((uint32_t) a[18])) + ((((uint32_t) a[17]) * ((uint32_t) a[19])) << 1);
  t[37] = (((uint32_t) a[18]) * ((uint32_t) a[19])) << 1;
  t[38] = ((uint32_t) a[19]) * ((uint32_t) a[19]);
  d[39] = norm13(d, t, 39);
}

static const uint32_t F256[] = {0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x001F, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0400, 0x0000, 0x0000, 0x1FF8, 0x1FFF, 0x01FF};
static const uint32_t P256_B[] = {0x004B, 0x1E93, 0x0F89, 0x1C78, 0x03BC, 0x187B, 0x114E, 0x1619, 0x1D06, 0x0328, 0x01AF, 0x0D31, 0x1557, 0x15DE, 0x1ECF, 0x127C, 0x0A3A, 0x0EC5, 0x118D, 0x00B5};
static void reduce_f256(uint32_t *d)
{
  uint32_t x;
  x = d[19] >> 9;
  d[19] &= 0x01FF;
  d[17] += x << 3;
  d[14] -= x << 10;
  d[7] -= x << 5;
  d[0] += x;
  norm13(d, d, 20);
}

static uint32_t reduce_final_f256(uint32_t *d)
{
  uint32_t t[20];
  uint32_t cc;
  int i;
  memcpy(t, d, sizeof(t));
  cc = 0;
  for (i = 0; i < 20; i++)
  {
    uint32_t w;
    w = (t[i] - F256[i]) - cc;
    cc = w >> 31;
    t[i] = w & 0x1FFF;
  }

  cc ^= 1;
  br_ccopy(cc, d, t, sizeof(t));
  return cc;
}

static void mul_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[40];
  uint32_t cc;
  int i;
  mul20(t, a, b);
  for (i = 39; i >= 20; i--)
  {
    uint32_t x;
    x = t[i];
    t[i - 2] += (*((int32_t *) (&x))) >> 6;
    t[i - 3] += (x << 7) & 0x1FFF;
    t[i - 4] -= (*((int32_t *) (&x))) >> 12;
    t[i - 5] -= (x << 1) & 0x1FFF;
    t[i - 12] -= (*((int32_t *) (&x))) >> 4;
    t[i - 13] -= (x << 9) & 0x1FFF;
    t[i - 19] += (*((int32_t *) (&x))) >> 9;
    t[i - 20] += (x << 4) & 0x1FFF;
  }

  cc = norm13(t, t, 20);
  cc = (cc << 4) | (t[19] >> 9);
  t[19] &= 0x01FF;
  t[17] += cc << 3;
  t[14] -= cc << 10;
  t[7] -= cc << 5;
  t[0] += cc;
  cc >>= 31;
  t[0] -= cc;
  t[7] += cc << 5;
  t[14] += cc << 10;
  t[17] -= cc << 3;
  t[19] += cc << 9;
  norm13(d, t, 20);
}

static void square_f256(uint32_t *d, const uint32_t *a)
{
  uint32_t t[40];
  uint32_t cc;
  int i;
  square20(t, a);
  for (i = 39; i >= 20; i--)
  {
    uint32_t x;
    x = t[i];
    t[i - 2] += (*((int32_t *) (&x))) >> 6;
    t[i - 3] += (x << 7) & 0x1FFF;
    t[i - 4] -= (*((int32_t *) (&x))) >> 12;
    t[i - 5] -= (x << 1) & 0x1FFF;
    t[i - 12] -= (*((int32_t *) (&x))) >> 4;
    t[i - 13] -= (x << 9) & 0x1FFF;
    t[i - 19] += (*((int32_t *) (&x))) >> 9;
    t[i - 20] += (x << 4) & 0x1FFF;
  }

  cc = norm13(t, t, 20);
  cc = (cc << 4) | (t[19] >> 9);
  t[19] &= 0x01FF;
  t[17] += cc << 3;
  t[14] -= cc << 10;
  t[7] -= cc << 5;
  t[0] += cc;
  cc >>= 31;
  t[0] -= cc;
  t[7] += cc << 5;
  t[14] += cc << 10;
  t[17] -= cc << 3;
  t[19] += cc << 9;
  norm13(d, t, 20);
}

typedef struct 
{
  uint32_t x[20];
  uint32_t y[20];
  uint32_t z[20];
} p256_jacobian;
static void p256_to_affine(p256_jacobian *P)
{
  uint32_t t1[20];
  uint32_t t2[20];
  int i;
  memcpy(t1, P->z, sizeof(P->z));
  for (i = 0; i < 30; i++)
  {
    square_f256(t1, t1);
    mul_f256(t1, t1, P->z);
  }

  memcpy(t2, P->z, sizeof(P->z));
  for (i = 1; i < 256; i++)
  {
    square_f256(t2, t2);
    switch (i)
    {
      case 31:

      case 190:

      case 221:

      case 252:
        mul_f256(t2, t2, t1);
        break;

      case 63:

      case 253:

      case 255:
        mul_f256(t2, t2, P->z);
        break;

    }

  }

  mul_f256(t1, t2, t2);
  mul_f256(P->x, t1, P->x);
  mul_f256(t1, t1, t2);
  mul_f256(P->y, t1, P->y);
  reduce_final_f256(P->x);
  reduce_final_f256(P->y);
  mul_f256(P->z, P->z, t2);
  reduce_final_f256(P->z);
}

static void p256_double(p256_jacobian *Q)
{
  uint32_t t1[20];
  uint32_t t2[20];
  uint32_t t3[20];
  uint32_t t4[20];
  int i;
  square_f256(t1, Q->z);
  for (i = 0; i < 20; i++)
  {
    t2[i] = ((F256[i] << 1) + Q->x[i]) - t1[i];
    t1[i] += Q->x[i];
  }

  norm13(t1, t1, 20);
  norm13(t2, t2, 20);
  mul_f256(t3, t1, t2);
  for (i = 0; i < 20; i++)
  {
    t1[i] = ((uint32_t) 3) * ((uint32_t) t3[i]);
  }

  norm13(t1, t1, 20);
  square_f256(t3, Q->y);
  for (i = 0; i < 20; i++)
  {
    t3[i] <<= 1;
  }

  norm13(t3, t3, 20);
  mul_f256(t2, Q->x, t3);
  for (i = 0; i < 20; i++)
  {
    t2[i] <<= 1;
  }

  norm13(t2, t2, 20);
  reduce_f256(t2);
  square_f256(Q->x, t1);
  for (i = 0; i < 20; i++)
  {
    Q->x[i] += (F256[i] << 2) - (t2[i] << 1);
  }

  norm13(Q->x, Q->x, 20);
  reduce_f256(Q->x);
  mul_f256(t4, Q->y, Q->z);
  for (i = 0; i < 20; i++)
  {
    Q->z[i] = t4[i] << 1;
  }

  norm13(Q->z, Q->z, 20);
  reduce_f256(Q->z);
  for (i = 0; i < 20; i++)
  {
    t2[i] += (F256[i] << 1) - Q->x[i];
  }

  norm13(t2, t2, 20);
  mul_f256(Q->y, t1, t2);
  square_f256(t4, t3);
  for (i = 0; i < 20; i++)
  {
    Q->y[i] += (F256[i] << 2) - (t4[i] << 1);
  }

  norm13(Q->y, Q->y, 20);
  reduce_f256(Q->y);
}

static uint32_t p256_add(p256_jacobian *P1, const p256_jacobian *P2)
{
  uint32_t t1[20];
  uint32_t t2[20];
  uint32_t t3[20];
  uint32_t t4[20];
  uint32_t t5[20];
  uint32_t t6[20];
  uint32_t t7[20];
  uint32_t ret;
  int i;
  square_f256(t3, P2->z);
  mul_f256(t1, P1->x, t3);
  mul_f256(t4, P2->z, t3);
  mul_f256(t3, P1->y, t4);
  square_f256(t4, P1->z);
  mul_f256(t2, P2->x, t4);
  mul_f256(t5, P1->z, t4);
  mul_f256(t4, P2->y, t5);
  for (i = 0; i < 20; i++)
  {
    t2[i] += (F256[i] << 1) - t1[i];
    t4[i] += (F256[i] << 1) - t3[i];
  }

  norm13(t2, t2, 20);
  norm13(t4, t4, 20);
  reduce_f256(t4);
  reduce_final_f256(t4);
  ret = 0;
  for (i = 0; i < 20; i++)
  {
    ret |= t4[i];
  }

  ret = (ret | (-ret)) >> 31;
  square_f256(t7, t2);
  mul_f256(t6, t1, t7);
  mul_f256(t5, t7, t2);
  square_f256(P1->x, t4);
  for (i = 0; i < 20; i++)
  {
    P1->x[i] += ((F256[i] << 3) - t5[i]) - (t6[i] << 1);
  }

  norm13(P1->x, P1->x, 20);
  reduce_f256(P1->x);
  for (i = 0; i < 20; i++)
  {
    t6[i] += (F256[i] << 1) - P1->x[i];
  }

  norm13(t6, t6, 20);
  mul_f256(P1->y, t4, t6);
  mul_f256(t1, t5, t3);
  for (i = 0; i < 20; i++)
  {
    P1->y[i] += (F256[i] << 1) - t1[i];
  }

  norm13(P1->y, P1->y, 20);
  reduce_f256(P1->y);
  mul_f256(t1, P1->z, P2->z);
  mul_f256(P1->z, t1, t2);
  return ret;
}

static uint32_t p256_add_mixed(p256_jacobian *P1, const p256_jacobian *P2)
{
  uint32_t t1[20];
  uint32_t t2[20];
  uint32_t t3[20];
  uint32_t t4[20];
  uint32_t t5[20];
  uint32_t t6[20];
  uint32_t t7[20];
  uint32_t ret;
  int i;
  memcpy(t1, P1->x, sizeof(t1));
  memcpy(t3, P1->y, sizeof(t3));
  square_f256(t4, P1->z);
  mul_f256(t2, P2->x, t4);
  mul_f256(t5, P1->z, t4);
  mul_f256(t4, P2->y, t5);
  for (i = 0; i < 20; i++)
  {
    t2[i] += (F256[i] << 1) - t1[i];
    t4[i] += (F256[i] << 1) - t3[i];
  }

  norm13(t2, t2, 20);
  norm13(t4, t4, 20);
  reduce_f256(t4);
  reduce_final_f256(t4);
  ret = 0;
  for (i = 0; i < 20; i++)
  {
    ret |= t4[i];
  }

  ret = (ret | (-ret)) >> 31;
  square_f256(t7, t2);
  mul_f256(t6, t1, t7);
  mul_f256(t5, t7, t2);
  square_f256(P1->x, t4);
  for (i = 0; i < 20; i++)
  {
    P1->x[i] += ((F256[i] << 3) - t5[i]) - (t6[i] << 1);
  }

  norm13(P1->x, P1->x, 20);
  reduce_f256(P1->x);
  for (i = 0; i < 20; i++)
  {
    t6[i] += (F256[i] << 1) - P1->x[i];
  }

  norm13(t6, t6, 20);
  mul_f256(P1->y, t4, t6);
  mul_f256(t1, t5, t3);
  for (i = 0; i < 20; i++)
  {
    P1->y[i] += (F256[i] << 1) - t1[i];
  }

  norm13(P1->y, P1->y, 20);
  reduce_f256(P1->y);
  mul_f256(P1->z, P1->z, t2);
  return ret;
}

static uint32_t p256_decode(p256_jacobian *P, const void *src, size_t len)
{
  const unsigned char *buf;
  uint32_t tx[20];
  uint32_t ty[20];
  uint32_t t1[20];
  uint32_t t2[20];
  uint32_t bad;
  int i;
  if (len != 65)
  {
    return 0;
  }
  buf = src;
  bad = NEQ(buf[0], 0x04);
  tx[19] = be8_to_le13(tx, buf + 1, 32);
  ty[19] = be8_to_le13(ty, buf + 33, 32);
  bad |= reduce_final_f256(tx);
  bad |= reduce_final_f256(ty);
  square_f256(t1, tx);
  mul_f256(t1, tx, t1);
  square_f256(t2, ty);
  for (i = 0; i < 20; i++)
  {
    t1[i] += (((F256[i] << 3) - (((uint32_t) 3) * ((uint32_t) tx[i]))) + P256_B[i]) - t2[i];
  }

  norm13(t1, t1, 20);
  reduce_f256(t1);
  reduce_final_f256(t1);
  for (i = 0; i < 20; i++)
  {
    bad |= t1[i];
  }

  memcpy(P->x, tx, sizeof(tx));
  memcpy(P->y, ty, sizeof(ty));
  memset(P->z, 0, sizeof(P->z));
  P->z[0] = 1;
  return NEQ(bad, 0) ^ 1;
}

static void p256_encode(void *dst, const p256_jacobian *P)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = 0x04;
  le13_to_be8(buf + 1, 32, P->x);
  le13_to_be8(buf + 33, 32, P->y);
}

static void p256_mul(p256_jacobian *P, const unsigned char *x, size_t xlen)
{
  uint32_t qz;
  p256_jacobian P2;
  p256_jacobian P3;
  p256_jacobian Q;
  p256_jacobian T;
  p256_jacobian U;
  P2 = *P;
  p256_double(&P2);
  P3 = *P;
  p256_add(&P3, &P2);
  memset(&Q, 0, sizeof(Q));
  qz = 1;
  while ((xlen--) > 0)
  {
    int k;
    for (k = 6; k >= 0; k -= 2)
    {
      uint32_t bits;
      uint32_t bnz;
      p256_double(&Q);
      p256_double(&Q);
      T = *P;
      U = Q;
      bits = ((*x) >> k) & ((uint32_t) 3);
      bnz = NEQ(bits, 0);
      br_ccopy(EQ(bits, 2), &T, &P2, sizeof(T));
      br_ccopy(EQ(bits, 3), &T, &P3, sizeof(T));
      p256_add(&U, &T);
      br_ccopy(bnz & qz, &Q, &T, sizeof(Q));
      br_ccopy(bnz & (~qz), &Q, &U, sizeof(Q));
      qz &= ~bnz;
    }

    x++;
  }

  *P = Q;
}

static const uint32_t Gwin[15][20] = {{0x04C60296, 0x02721176, 0x19D00F4A, 0x102517AC, 0x13B8037D, 0x0748103C, 0x1E730E56, 0x08481FE2, 0x0F97012C, 0x00D605F4, 0x1DFA11F5, 0x0C801A0D, 0x0F670CBB, 0x0AED0CC5, 0x115E0E33, 0x181F0785, 0x13F514A7, 0x0FF30E3B, 0x17171E1A, 0x009F18D0}, {0x1B341978, 0x16911F11, 0x0D9A1A60, 0x1C4E1FC8, 0x1E040969, 0x096A06B0, 0x091C0030, 0x09EF1A29, 0x18C40D03, 0x00F91C9E, 0x13C313D1, 0x096F0748, 0x011419E0, 0x1CC713A6, 0x1DD31DAD, 0x1EE80C36, 0x1ECD0C69, 0x1A0800A4, 0x08861B8E, 0x000E1DD5}, {0x173F1D6C, 0x02CC06F1, 0x14C21FB4, 0x043D1EB6, 0x0F3606B7, 0x1A971C59, 0x1BF71951, 0x01481323, 0x068D0633, 0x00BD12F9, 0x13EA1032, 0x136209E8, 0x1C1E19A7, 0x06C7013E, 0x06C10AB0, 0x14C908BB, 0x05830CE1, 0x1FEF18DD, 0x00620998, 0x010E0D19}, {0x18180852, 0x0604111A, 0x0B771509, 0x1B6F0156, 0x00181FE2, 0x1DCC0AF4, 0x16EF0659, 0x11F70E80, 0x11A912D0, 0x01C414D2, 0x027618C6, 0x05840FC6, 0x100215C4, 0x187E0C3B, 0x12771C96, 0x150C0B5D, 0x0FF705FD, 0x07981C67, 0x1AD20C63, 0x01C11C55}, {0x1E8113ED, 0x0A940370, 0x12920215, 0x1FA31D6F, 0x1F7C0C82, 0x10CD03F7, 0x02640560, 0x081A0B5E, 0x1BD21151, 0x00A21642, 0x0D0B0DA4, 0x0176113F, 0x04440D1D, 0x001A1360, 0x1068012F, 0x1F141E49, 0x10DF136B, 0x0E4F162B, 0x0D44104A, 0x01C1105F}, {0x011411A9, 0x01551A4F, 0x0ADA0C6B, 0x01BD0EC8, 0x18120C74, 0x112F1778, 0x099202CB, 0x0C05124B, 0x195316A4, 0x01600685, 0x1E3B1FE2, 0x189014E3, 0x0B5E1FD7, 0x0E0311F8, 0x08E000F7, 0x174E00DE, 0x160702DF, 0x1B5A15BF, 0x03A11237, 0x01D01704}, {0x0C3D12A3, 0x0C501C0C, 0x17AD1300, 0x1715003F, 0x03F719F8, 0x18031ED8, 0x1D980667, 0x0F681896, 0x1B7D00BF, 0x011C14CE, 0x0FA000B4, 0x1C3501B0, 0x0D901C55, 0x06790C10, 0x029E0736, 0x0DEB0400, 0x034F183A, 0x030619B4, 0x0DEF0033, 0x00E71AC7}, {0x1B7D1393, 0x1B3B1076, 0x0BED1B4D, 0x13011F3A, 0x0E0E1238, 0x156A132B, 0x013A02D3, 0x160A0D01, 0x1CED1EE9, 0x00C5165D, 0x184C157E, 0x08141A83, 0x153C0DA5, 0x1ED70F9D, 0x05170D51, 0x02CF13B8, 0x18AE1771, 0x1B04113F, 0x05EC11E9, 0x015A16B3}, {0x04A41EE0, 0x1D1412E4, 0x1C591D79, 0x118511B7, 0x14F00ACB, 0x1AE31E1C, 0x049C0D51, 0x016E061E, 0x1DB71EDF, 0x01D41A35, 0x0E8208FA, 0x14441293, 0x011F1E85, 0x1D54137A, 0x026B114F, 0x151D0832, 0x00A50964, 0x1F9C1E1C, 0x064B12C9, 0x005409D1}, {0x062B123F, 0x0C0D0501, 0x183704C3, 0x08E31120, 0x0A2E0A6C, 0x14440FED, 0x090A0D1E, 0x13271964, 0x0B590A3A, 0x019D1D9B, 0x05780773, 0x09770A91, 0x0F770CA3, 0x053F19D4, 0x02C80DED, 0x1A761304, 0x091E0DD9, 0x15D201B8, 0x151109AA, 0x010F0198}, {0x05E101D1, 0x072314DD, 0x045F1433, 0x1A041541, 0x10B3142E, 0x01840736, 0x1C1B19DB, 0x098B0418, 0x1DBC083B, 0x007D1444, 0x01511740, 0x11DD1F3A, 0x04ED0E2F, 0x1B4B1A62, 0x10480D04, 0x09E911A2, 0x04211AFA, 0x19140893, 0x04D60CC4, 0x01210648}, {0x112703C4, 0x018B1BA1, 0x164C1D50, 0x05160BE0, 0x0BCC1830, 0x01CB1554, 0x13291732, 0x1B2B1918, 0x0DED0817, 0x00E80775, 0x0A2401D3, 0x0BFE08B3, 0x0E531199, 0x058616E9, 0x04770B91, 0x110F0C55, 0x19C11554, 0x0BFB1159, 0x03541C38, 0x000E1C2D}, {0x10390C01, 0x02BB0751, 0x0AC5098E, 0x096C17AB, 0x03C90E28, 0x10BD18BF, 0x002E1F2D, 0x092B0986, 0x1BD700AC, 0x002E1F20, 0x1E3D1FD8, 0x077718BB, 0x06F919C4, 0x187407ED, 0x11370E14, 0x081E139C, 0x00481ADB, 0x14AB0289, 0x066A0EBE, 0x00C70ED6}, {0x0694120B, 0x124E1CC9, 0x0E2F0570, 0x17CF081A, 0x078906AC, 0x066D17CF, 0x1B3207F4, 0x0C5705E9, 0x10001C38, 0x00A919DE, 0x06851375, 0x0F900BD8, 0x080401BA, 0x0EEE0D42, 0x1B8B11EA, 0x0B4519F0, 0x090F18C0, 0x062E1508, 0x0DD909F4, 0x01EB067C}, {0x0CDC1D5F, 0x0D1818F9, 0x07781636, 0x125B18E8, 0x0D7003AF, 0x13110099, 0x1D9B1899, 0x175C1EB7, 0x0E34171A, 0x01E01153, 0x081A0F36, 0x0B391783, 0x1D1F147E, 0x19CE16D7, 0x11511B21, 0x1F2C10F9, 0x12CA0E51, 0x05A31D39, 0x171A192E, 0x016B0E4F}};
static void lookup_Gwin(p256_jacobian *T, uint32_t idx)
{
  uint32_t xy[20];
  uint32_t k;
  size_t u;
  memset(xy, 0, sizeof(xy));
  for (k = 0; k < 15; k++)
  {
    uint32_t m;
    m = -EQ(idx, k + 1);
    for (u = 0; u < 20; u++)
    {
      xy[u] |= m & Gwin[k][u];
    }

  }

  for (u = 0; u < 10; u++)
  {
    T->x[(u << 1) + 0] = xy[u] & 0xFFFF;
    T->x[(u << 1) + 1] = xy[u] >> 16;
    T->y[(u << 1) + 0] = xy[u + 10] & 0xFFFF;
    T->y[(u << 1) + 1] = xy[u + 10] >> 16;
  }

  memset(T->z, 0, sizeof(T->z));
  T->z[0] = 1;
}

static void p256_mulgen(p256_jacobian *P, const unsigned char *x, size_t xlen)
{
  p256_jacobian Q;
  uint32_t qz;
  memset(&Q, 0, sizeof(Q));
  qz = 1;
  while ((xlen--) > 0)
  {
    int k;
    unsigned int bx;
    bx = *(x++);
    for (k = 0; k < 2; k++)
    {
      uint32_t bits;
      uint32_t bnz;
      p256_jacobian T;
      p256_jacobian U;
      p256_double(&Q);
      p256_double(&Q);
      p256_double(&Q);
      p256_double(&Q);
      bits = (bx >> 4) & 0x0F;
      bnz = NEQ(bits, 0);
      lookup_Gwin(&T, bits);
      U = Q;
      p256_add_mixed(&U, &T);
      br_ccopy(bnz & qz, &Q, &T, sizeof(Q));
      br_ccopy(bnz & (~qz), &Q, &U, sizeof(Q));
      qz &= ~bnz;
      bx <<= 4;
    }

  }

  *P = Q;
}

uint32_t api_muladd(unsigned char *A, const unsigned char *B, size_t len, const unsigned char *x, size_t xlen, const unsigned char *y, size_t ylen, int curve)
{
  p256_jacobian P;
  p256_jacobian Q;
  uint32_t r;
  uint32_t t;
  uint32_t z;
  int i;
  (void) curve;
  r = p256_decode(&P, A, len);
  p256_mul(&P, x, xlen);
  if (B == ((void *) 0))
  {
    p256_mulgen(&Q, y, ylen);
  }
  else
  {
    r &= p256_decode(&Q, B, len);
    p256_mul(&Q, y, ylen);
  }
  t = p256_add(&P, &Q);
  reduce_final_f256(P.z);
  z = 0;
  for (i = 0; i < 20; i++)
  {
    z |= P.z[i];
  }

  z = EQ(z, 0);
  p256_double(&Q);
  br_ccopy(z & (~t), &P, &Q, sizeof(Q));
  p256_to_affine(&P);
  p256_encode(A, &P);
  r &= ~(z & t);
  return r;
}

