typedef int int32_t;
typedef unsigned int uint32_t;
void add_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t w;
  uint32_t cc;
  int i;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    w = (a[i] + b[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

  w >>= 16;
  d[8] &= 0xFFFF;
  d[3] -= w << 6;
  d[6] -= w << 12;
  d[7] += w << 14;
  cc = w;
  for (i = 0; i < 9; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = (*((int32_t *) (&w))) >> 30;
  }

}

