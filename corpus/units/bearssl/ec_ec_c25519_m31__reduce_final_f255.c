typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
uint32_t reduce_final_f255(uint32_t *d)
{
  uint32_t t[9];
  uint32_t cc;
  int i;
  memcpy(t, d, sizeof(t));
  cc = 19;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = t[i] + cc;
    cc = w >> 30;
    t[i] = w & 0x3FFFFFFF;
  }

  cc = t[8] >> 15;
  t[8] &= 0x7FFF;
  br_ccopy(cc, d, t, sizeof(t));
  return cc;
}

