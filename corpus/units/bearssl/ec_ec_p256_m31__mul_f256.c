typedef int int32_t;
typedef long int64_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
static void mul9(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint64_t t[17];
  uint64_t cc;
  int i;
  t[0] = ((uint64_t) a[0]) * ((uint64_t) b[0]);
  t[1] = (((uint64_t) a[0]) * ((uint64_t) b[1])) + (((uint64_t) a[1]) * ((uint64_t) b[0]));
  t[2] = ((((uint64_t) a[0]) * ((uint64_t) b[2])) + (((uint64_t) a[1]) * ((uint64_t) b[1]))) + (((uint64_t) a[2]) * ((uint64_t) b[0]));
  t[3] = (((((uint64_t) a[0]) * ((uint64_t) b[3])) + (((uint64_t) a[1]) * ((uint64_t) b[2]))) + (((uint64_t) a[2]) * ((uint64_t) b[1]))) + (((uint64_t) a[3]) * ((uint64_t) b[0]));
  t[4] = ((((((uint64_t) a[0]) * ((uint64_t) b[4])) + (((uint64_t) a[1]) * ((uint64_t) b[3]))) + (((uint64_t) a[2]) * ((uint64_t) b[2]))) + (((uint64_t) a[3]) * ((uint64_t) b[1]))) + (((uint64_t) a[4]) * ((uint64_t) b[0]));
  t[5] = (((((((uint64_t) a[0]) * ((uint64_t) b[5])) + (((uint64_t) a[1]) * ((uint64_t) b[4]))) + (((uint64_t) a[2]) * ((uint64_t) b[3]))) + (((uint64_t) a[3]) * ((uint64_t) b[2]))) + (((uint64_t) a[4]) * ((uint64_t) b[1]))) + (((uint64_t) a[5]) * ((uint64_t) b[0]));
  t[6] = ((((((((uint64_t) a[0]) * ((uint64_t) b[6])) + (((uint64_t) a[1]) * ((uint64_t) b[5]))) + (((uint64_t) a[2]) * ((uint64_t) b[4]))) + (((uint64_t) a[3]) * ((uint64_t) b[3]))) + (((uint64_t) a[4]) * ((uint64_t) b[2]))) + (((uint64_t) a[5]) * ((uint64_t) b[1]))) + (((uint64_t) a[6]) * ((uint64_t) b[0]));
  t[7] = (((((((((uint64_t) a[0]) * ((uint64_t) b[7])) + (((uint64_t) a[1]) * ((uint64_t) b[6]))) + (((uint64_t) a[2]) * ((uint64_t) b[5]))) + (((uint64_t) a[3]) * ((uint64_t) b[4]))) + (((uint64_t) a[4]) * ((uint64_t) b[3]))) + (((uint64_t) a[5]) * ((uint64_t) b[2]))) + (((uint64_t) a[6]) * ((uint64_t) b[1]))) + (((uint64_t) a[7]) * ((uint64_t) b[0]));
  t[8] = ((((((((((uint64_t) a[0]) * ((uint64_t) b[8])) + (((uint64_t) a[1]) * ((uint64_t) b[7]))) + (((uint64_t) a[2]) * ((uint64_t) b[6]))) + (((uint64_t) a[3]) * ((uint64_t) b[5]))) + (((uint64_t) a[4]) * ((uint64_t) b[4]))) + (((uint64_t) a[5]) * ((uint64_t) b[3]))) + (((uint64_t) a[6]) * ((uint64_t) b[2]))) + (((uint64_t) a[7]) * ((uint64_t) b[1]))) + (((uint64_t) a[8]) * ((uint64_t) b[0]));
  t[9] = (((((((((uint64_t) a[1]) * ((uint64_t) b[8])) + (((uint64_t) a[2]) * ((uint64_t) b[7]))) + (((uint64_t) a[3]) * ((uint64_t) b[6]))) + (((uint64_t) a[4]) * ((uint64_t) b[5]))) + (((uint64_t) a[5]) * ((uint64_t) b[4]))) + (((uint64_t) a[6]) * ((uint64_t) b[3]))) + (((uint64_t) a[7]) * ((uint64_t) b[2]))) + (((uint64_t) a[8]) * ((uint64_t) b[1]));
  t[10] = ((((((((uint64_t) a[2]) * ((uint64_t) b[8])) + (((uint64_t) a[3]) * ((uint64_t) b[7]))) + (((uint64_t) a[4]) * ((uint64_t) b[6]))) + (((uint64_t) a[5]) * ((uint64_t) b[5]))) + (((uint64_t) a[6]) * ((uint64_t) b[4]))) + (((uint64_t) a[7]) * ((uint64_t) b[3]))) + (((uint64_t) a[8]) * ((uint64_t) b[2]));
  t[11] = (((((((uint64_t) a[3]) * ((uint64_t) b[8])) + (((uint64_t) a[4]) * ((uint64_t) b[7]))) + (((uint64_t) a[5]) * ((uint64_t) b[6]))) + (((uint64_t) a[6]) * ((uint64_t) b[5]))) + (((uint64_t) a[7]) * ((uint64_t) b[4]))) + (((uint64_t) a[8]) * ((uint64_t) b[3]));
  t[12] = ((((((uint64_t) a[4]) * ((uint64_t) b[8])) + (((uint64_t) a[5]) * ((uint64_t) b[7]))) + (((uint64_t) a[6]) * ((uint64_t) b[6]))) + (((uint64_t) a[7]) * ((uint64_t) b[5]))) + (((uint64_t) a[8]) * ((uint64_t) b[4]));
  t[13] = (((((uint64_t) a[5]) * ((uint64_t) b[8])) + (((uint64_t) a[6]) * ((uint64_t) b[7]))) + (((uint64_t) a[7]) * ((uint64_t) b[6]))) + (((uint64_t) a[8]) * ((uint64_t) b[5]));
  t[14] = ((((uint64_t) a[6]) * ((uint64_t) b[8])) + (((uint64_t) a[7]) * ((uint64_t) b[7]))) + (((uint64_t) a[8]) * ((uint64_t) b[6]));
  t[15] = (((uint64_t) a[7]) * ((uint64_t) b[8])) + (((uint64_t) a[8]) * ((uint64_t) b[7]));
  t[16] = ((uint64_t) a[8]) * ((uint64_t) b[8]);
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

void mul_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[18];
  uint64_t s[18];
  uint64_t cc;
  uint64_t x;
  uint32_t z;
  uint32_t c;
  int i;
  mul9(t, a, b);
  for (i = 0; i < 18; i++)
  {
    s[i] = t[i];
  }

  for (i = 17; i >= 9; i--)
  {
    uint64_t y;
    y = s[i];
    s[i - 1] += (*((int64_t *) (&y))) >> 2;
    s[i - 2] += (y << 28) & 0x3FFFFFFF;
    s[i - 2] -= (*((int64_t *) (&y))) >> 4;
    s[i - 3] -= (y << 26) & 0x3FFFFFFF;
    s[i - 5] -= (*((int64_t *) (&y))) >> 10;
    s[i - 6] -= (y << 20) & 0x3FFFFFFF;
    s[i - 8] += (*((int64_t *) (&y))) >> 16;
    s[i - 9] += (y << 14) & 0x3FFFFFFF;
  }

  cc = 0;
  for (i = 0; i < 9; i++)
  {
    x = s[i] + cc;
    d[i] = ((uint32_t) x) & 0x3FFFFFFF;
    cc = (*((int64_t *) (&x))) >> 30;
  }

  cc = (*((int64_t *) (&x))) >> 16;
  d[8] &= 0xFFFF;
  z = (uint32_t) cc;
  d[3] -= z << 6;
  d[6] -= (z << 12) & 0x3FFFFFFF;
  d[7] -= (*((int32_t *) (&z))) >> 18;
  d[7] += (z << 14) & 0x3FFFFFFF;
  d[8] += (*((int32_t *) (&z))) >> 16;
  c = z >> 31;
  d[0] -= c;
  d[3] += c << 6;
  d[6] += c << 12;
  d[7] -= c << 14;
  d[8] += c << 16;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = d[i] + z;
    d[i] = w & 0x3FFFFFFF;
    z = (*((int32_t *) (&w))) >> 30;
  }

}

