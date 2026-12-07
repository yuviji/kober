typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void f255_mul_a24(uint32_t *d, const uint32_t *a)
{
  int i;
  uint64_t cc;
  uint64_t w;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    w = (((uint64_t) a[i]) * ((uint64_t) 121665)) + cc;
    d[i] = ((uint32_t) w) & 0x3FFFFFFF;
    cc = w >> 30;
  }

  cc = ((uint64_t) ((uint32_t) (w >> 15))) * ((uint64_t) 19);
  d[8] &= 0x7FFF;
  for (i = 0; i < 9; i++)
  {
    w = ((uint64_t) d[i]) + cc;
    d[i] = w & 0x3FFFFFFF;
    cc = w >> 30;
  }

}

