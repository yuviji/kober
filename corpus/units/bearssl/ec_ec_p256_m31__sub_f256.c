typedef int int32_t;
typedef unsigned int uint32_t;
void sub_f256(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t w;
  uint32_t cc;
  int i;
  w = (a[0] - b[0]) - 0x00002;
  d[0] = w & 0x3FFFFFFF;
  w = (a[1] - b[1]) + ((*((int32_t *) (&w))) >> 30);
  d[1] = w & 0x3FFFFFFF;
  w = (a[2] - b[2]) + ((*((int32_t *) (&w))) >> 30);
  d[2] = w & 0x3FFFFFFF;
  w = ((a[3] - b[3]) + ((*((int32_t *) (&w))) >> 30)) + 0x00080;
  d[3] = w & 0x3FFFFFFF;
  w = (a[4] - b[4]) + ((*((int32_t *) (&w))) >> 30);
  d[4] = w & 0x3FFFFFFF;
  w = (a[5] - b[5]) + ((*((int32_t *) (&w))) >> 30);
  d[5] = w & 0x3FFFFFFF;
  w = ((a[6] - b[6]) + ((*((int32_t *) (&w))) >> 30)) + 0x02000;
  d[6] = w & 0x3FFFFFFF;
  w = ((a[7] - b[7]) + ((*((int32_t *) (&w))) >> 30)) - 0x08000;
  d[7] = w & 0x3FFFFFFF;
  w = ((a[8] - b[8]) + ((*((int32_t *) (&w))) >> 30)) + 0x20000;
  d[8] = w & 0xFFFF;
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

