typedef int int32_t;
typedef unsigned int uint32_t;
void f255_sub(uint32_t *d, const uint32_t *a, const uint32_t *b)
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

