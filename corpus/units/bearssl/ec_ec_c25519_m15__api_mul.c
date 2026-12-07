typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef int int32_t;
typedef unsigned int uint32_t;
void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
static uint32_t le8_to_le13(uint32_t *dst, const unsigned char *src, size_t len)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    acc |= ((uint32_t) (*(src++))) << acc_len;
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

static void le13_to_le8(unsigned char *dst, size_t len, const uint32_t *src)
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
    *(dst++) = (unsigned char) acc;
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

static uint32_t reduce_final_f255(uint32_t *d)
{
  uint32_t t[20];
  uint32_t cc;
  int i;
  memcpy(t, d, sizeof(t));
  cc = 19;
  for (i = 0; i < 20; i++)
  {
    uint32_t w;
    w = t[i] + cc;
    cc = w >> 13;
    t[i] = w & 0x1FFF;
  }

  cc = t[19] >> 8;
  t[19] &= 0xFF;
  br_ccopy(cc, d, t, sizeof(t));
  return cc;
}

static void f255_mulgen(uint32_t *d, const uint32_t *a, const uint32_t *b, int square)
{
  uint32_t t[40];
  uint32_t cc;
  uint32_t w;
  if (square)
  {
    square20(t, a);
  }
  else
  {
    mul20(t, a, b);
  }
  cc = ((uint32_t) (t[19] >> 8)) * ((uint32_t) 19);
  t[19] &= 0xFF;
  do
  {
    w = (t[0] + cc) + (((uint32_t) t[0 + 20]) * ((uint32_t) 608));
    t[0] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[1] + cc) + (((uint32_t) t[1 + 20]) * ((uint32_t) 608));
    t[1] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[2] + cc) + (((uint32_t) t[2 + 20]) * ((uint32_t) 608));
    t[2] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[3] + cc) + (((uint32_t) t[3 + 20]) * ((uint32_t) 608));
    t[3] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[4] + cc) + (((uint32_t) t[4 + 20]) * ((uint32_t) 608));
    t[4] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[5] + cc) + (((uint32_t) t[5 + 20]) * ((uint32_t) 608));
    t[5] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[6] + cc) + (((uint32_t) t[6 + 20]) * ((uint32_t) 608));
    t[6] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[7] + cc) + (((uint32_t) t[7 + 20]) * ((uint32_t) 608));
    t[7] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[8] + cc) + (((uint32_t) t[8 + 20]) * ((uint32_t) 608));
    t[8] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[9] + cc) + (((uint32_t) t[9 + 20]) * ((uint32_t) 608));
    t[9] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[10] + cc) + (((uint32_t) t[10 + 20]) * ((uint32_t) 608));
    t[10] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[11] + cc) + (((uint32_t) t[11 + 20]) * ((uint32_t) 608));
    t[11] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[12] + cc) + (((uint32_t) t[12 + 20]) * ((uint32_t) 608));
    t[12] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[13] + cc) + (((uint32_t) t[13 + 20]) * ((uint32_t) 608));
    t[13] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[14] + cc) + (((uint32_t) t[14 + 20]) * ((uint32_t) 608));
    t[14] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[15] + cc) + (((uint32_t) t[15 + 20]) * ((uint32_t) 608));
    t[15] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[16] + cc) + (((uint32_t) t[16 + 20]) * ((uint32_t) 608));
    t[16] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[17] + cc) + (((uint32_t) t[17 + 20]) * ((uint32_t) 608));
    t[17] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[18] + cc) + (((uint32_t) t[18 + 20]) * ((uint32_t) 608));
    t[18] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = (t[19] + cc) + (((uint32_t) t[19 + 20]) * ((uint32_t) 608));
    t[19] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  cc = ((uint32_t) (w >> 8)) * ((uint32_t) 19);
  t[19] &= 0xFF;
  do
  {
    w = t[0] + cc;
    d[0] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[1] + cc;
    d[1] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[2] + cc;
    d[2] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[3] + cc;
    d[3] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[4] + cc;
    d[4] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[5] + cc;
    d[5] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[6] + cc;
    d[6] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[7] + cc;
    d[7] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[8] + cc;
    d[8] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[9] + cc;
    d[9] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[10] + cc;
    d[10] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[11] + cc;
    d[11] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[12] + cc;
    d[12] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[13] + cc;
    d[13] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[14] + cc;
    d[14] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[15] + cc;
    d[15] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[16] + cc;
    d[16] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[17] + cc;
    d[17] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[18] + cc;
    d[18] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
  do
  {
    w = t[19] + cc;
    d[19] = w & 0x1FFF;
    cc = w >> 13;
  }
  while (0);
}

static void f255_add(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  int i;
  uint32_t cc;
  uint32_t w;
  cc = 0;
  for (i = 0; i < 20; i++)
  {
    w = (a[i] + b[i]) + cc;
    d[i] = w & 0x1FFF;
    cc = w >> 13;
  }

  cc = ((uint32_t) (w >> 8)) * ((uint32_t) 19);
  d[19] &= 0xFF;
  for (i = 0; i < 20; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x1FFF;
    cc = w >> 13;
  }

}

static void f255_sub(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  int i;
  uint32_t cc;
  uint32_t w;
  cc = (uint32_t) (-38);
  for (i = 0; i < 20; i++)
  {
    w = (a[i] - b[i]) + cc;
    d[i] = w & 0x1FFF;
    cc = (*((int32_t *) (&w))) >> 13;
  }

  cc = ((uint32_t) ((w + 0x200) >> 8)) * ((uint32_t) 19);
  d[19] &= 0xFF;
  for (i = 0; i < 20; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x1FFF;
    cc = w >> 13;
  }

}

static void f255_mul_a24(uint32_t *d, const uint32_t *a)
{
  int i;
  uint32_t cc;
  uint32_t w;
  cc = 0;
  for (i = 0; i < 20; i++)
  {
    w = (((uint32_t) a[i]) * ((uint32_t) 121665)) + cc;
    d[i] = w & 0x1FFF;
    cc = w >> 13;
  }

  cc = ((uint32_t) (w >> 8)) * ((uint32_t) 19);
  d[19] &= 0xFF;
  for (i = 0; i < 20; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x1FFF;
    cc = w >> 13;
  }

}

static void cswap(uint32_t *a, uint32_t *b, uint32_t ctl)
{
  int i;
  ctl = -ctl;
  for (i = 0; i < 20; i++)
  {
    uint32_t aw;
    uint32_t bw;
    uint32_t tw;
    aw = a[i];
    bw = b[i];
    tw = ctl & (aw ^ bw);
    a[i] = aw ^ tw;
    b[i] = bw ^ tw;
  }

}

uint32_t api_mul(unsigned char *G, size_t Glen, const unsigned char *kb, size_t kblen, int curve)
{
  uint32_t x1[20];
  uint32_t x2[20];
  uint32_t x3[20];
  uint32_t z2[20];
  uint32_t z3[20];
  uint32_t a[20];
  uint32_t aa[20];
  uint32_t b[20];
  uint32_t bb[20];
  uint32_t c[20];
  uint32_t d[20];
  uint32_t e[20];
  uint32_t da[20];
  uint32_t cb[20];
  unsigned char k[32];
  uint32_t swap;
  int i;
  (void) curve;
  if ((Glen != 32) || (kblen > 32))
  {
    return 0;
  }
  G[31] &= 0x7F;
  x1[19] = le8_to_le13(x1, G, 32);
  memcpy(x3, x1, sizeof(x1));
  memset(z2, 0, sizeof(z2));
  memset(x2, 0, sizeof(x2));
  x2[0] = 1;
  memset(z3, 0, sizeof(z3));
  z3[0] = 1;
  memcpy(k, kb, kblen);
  memset(k + kblen, 0, (sizeof(k)) - kblen);
  k[0] &= 0xF8;
  k[31] &= 0x7F;
  k[31] |= 0x40;
  swap = 0;
  for (i = 254; i >= 0; i--)
  {
    uint32_t kt;
    kt = (k[i >> 3] >> (i & 7)) & 1;
    swap ^= kt;
    cswap(x2, x3, swap);
    cswap(z2, z3, swap);
    swap = kt;
    f255_add(a, x2, z2);
    f255_mulgen(aa, a, a, 1);
    f255_sub(b, x2, z2);
    f255_mulgen(bb, b, b, 1);
    f255_sub(e, aa, bb);
    f255_add(c, x3, z3);
    f255_sub(d, x3, z3);
    f255_mulgen(da, d, a, 0);
    f255_mulgen(cb, c, b, 0);
    f255_add(x3, da, cb);
    f255_mulgen(x3, x3, x3, 1);
    f255_sub(z3, da, cb);
    f255_mulgen(z3, z3, z3, 1);
    f255_mulgen(z3, z3, x1, 0);
    f255_mulgen(x2, aa, bb, 0);
    f255_mul_a24(z2, e);
    f255_add(z2, z2, aa);
    f255_mulgen(z2, e, z2, 0);
  }

  cswap(x2, x3, swap);
  cswap(z2, z3, swap);
  memcpy(a, z2, sizeof(z2));
  for (i = 0; i < 15; i++)
  {
    f255_mulgen(a, a, a, 1);
    f255_mulgen(a, a, z2, 0);
  }

  memcpy(b, a, sizeof(a));
  for (i = 0; i < 14; i++)
  {
    int j;
    for (j = 0; j < 16; j++)
    {
      f255_mulgen(b, b, b, 1);
    }

    f255_mulgen(b, b, a, 0);
  }

  for (i = 14; i >= 0; i--)
  {
    f255_mulgen(b, b, b, 1);
    if ((0xFFEB >> i) & 1)
    {
      f255_mulgen(b, z2, b, 0);
    }
  }

  f255_mulgen(x2, x2, b, 0);
  reduce_final_f255(x2);
  le13_to_le8(G, 32, x2);
  return 1;
}

