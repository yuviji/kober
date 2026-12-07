typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
static void square9(uint32_t *d, const uint32_t *a)
{
  uint64_t t[17];
  uint64_t cc;
  int i;
  t[0] = ((uint64_t) a[0]) * ((uint64_t) a[0]);
  t[1] = (((uint64_t) a[0]) * ((uint64_t) a[1])) << 1;
  t[2] = (((uint64_t) a[1]) * ((uint64_t) a[1])) + ((((uint64_t) a[0]) * ((uint64_t) a[2])) << 1);
  t[3] = ((((uint64_t) a[0]) * ((uint64_t) a[3])) + (((uint64_t) a[1]) * ((uint64_t) a[2]))) << 1;
  t[4] = (((uint64_t) a[2]) * ((uint64_t) a[2])) + (((((uint64_t) a[0]) * ((uint64_t) a[4])) + (((uint64_t) a[1]) * ((uint64_t) a[3]))) << 1);
  t[5] = (((((uint64_t) a[0]) * ((uint64_t) a[5])) + (((uint64_t) a[1]) * ((uint64_t) a[4]))) + (((uint64_t) a[2]) * ((uint64_t) a[3]))) << 1;
  t[6] = (((uint64_t) a[3]) * ((uint64_t) a[3])) + ((((((uint64_t) a[0]) * ((uint64_t) a[6])) + (((uint64_t) a[1]) * ((uint64_t) a[5]))) + (((uint64_t) a[2]) * ((uint64_t) a[4]))) << 1);
  t[7] = ((((((uint64_t) a[0]) * ((uint64_t) a[7])) + (((uint64_t) a[1]) * ((uint64_t) a[6]))) + (((uint64_t) a[2]) * ((uint64_t) a[5]))) + (((uint64_t) a[3]) * ((uint64_t) a[4]))) << 1;
  t[8] = (((uint64_t) a[4]) * ((uint64_t) a[4])) + (((((((uint64_t) a[0]) * ((uint64_t) a[8])) + (((uint64_t) a[1]) * ((uint64_t) a[7]))) + (((uint64_t) a[2]) * ((uint64_t) a[6]))) + (((uint64_t) a[3]) * ((uint64_t) a[5]))) << 1);
  t[9] = ((((((uint64_t) a[1]) * ((uint64_t) a[8])) + (((uint64_t) a[2]) * ((uint64_t) a[7]))) + (((uint64_t) a[3]) * ((uint64_t) a[6]))) + (((uint64_t) a[4]) * ((uint64_t) a[5]))) << 1;
  t[10] = (((uint64_t) a[5]) * ((uint64_t) a[5])) + ((((((uint64_t) a[2]) * ((uint64_t) a[8])) + (((uint64_t) a[3]) * ((uint64_t) a[7]))) + (((uint64_t) a[4]) * ((uint64_t) a[6]))) << 1);
  t[11] = (((((uint64_t) a[3]) * ((uint64_t) a[8])) + (((uint64_t) a[4]) * ((uint64_t) a[7]))) + (((uint64_t) a[5]) * ((uint64_t) a[6]))) << 1;
  t[12] = (((uint64_t) a[6]) * ((uint64_t) a[6])) + (((((uint64_t) a[4]) * ((uint64_t) a[8])) + (((uint64_t) a[5]) * ((uint64_t) a[7]))) << 1);
  t[13] = ((((uint64_t) a[5]) * ((uint64_t) a[8])) + (((uint64_t) a[6]) * ((uint64_t) a[7]))) << 1;
  t[14] = (((uint64_t) a[7]) * ((uint64_t) a[7])) + ((((uint64_t) a[6]) * ((uint64_t) a[8])) << 1);
  t[15] = (((uint64_t) a[7]) * ((uint64_t) a[8])) << 1;
  t[16] = ((uint64_t) a[8]) * ((uint64_t) a[8]);
  cc = 0;
  for (i = 0; i < 17; i++)
  {
    uint64_t w;
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  d[17] = (uint32_t) cc;
}

void f255_square(uint32_t *d, const uint32_t *a)
{
  uint32_t t[18];
  uint64_t cc;
  uint64_t w;
  int i;
  square9(t, a);
  cc = ((uint64_t) (t[8] >> 15)) * ((uint64_t) 19);
  t[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = (((uint64_t) t[i]) + cc) + (((uint64_t) t[i + 9]) * ((uint64_t) 622592));
    t[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint64_t) (w >> 15)) * ((uint64_t) 19);
  t[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = t[i] + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

