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

void f255_mulgen(uint32_t *d, const uint32_t *a, const uint32_t *b, int square)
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

