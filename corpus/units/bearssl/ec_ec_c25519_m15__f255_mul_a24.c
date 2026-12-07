typedef unsigned int uint32_t;
void f255_mul_a24(uint32_t *d, const uint32_t *a)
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

