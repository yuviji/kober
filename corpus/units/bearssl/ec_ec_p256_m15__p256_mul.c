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

void p256_mul(p256_jacobian *P, const unsigned char *x, size_t xlen)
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

