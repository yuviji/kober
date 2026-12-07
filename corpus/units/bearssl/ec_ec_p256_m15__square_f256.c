typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned int uint32_t;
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

void square_f256(uint32_t *d, const uint32_t *a)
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

