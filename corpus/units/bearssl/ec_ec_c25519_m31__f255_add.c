typedef unsigned int uint32_t;
void f255_add(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  int i;
  uint32_t cc;
  uint32_t w;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    w = (a[i] + b[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint32_t) (w >> 15)) * ((uint32_t) 19);
  d[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = d[i] + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

