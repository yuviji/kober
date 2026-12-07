typedef unsigned long size_t;
typedef unsigned int uint32_t;
void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
static const uint32_t F256[] = {0x3FFFFFFF, 0x3FFFFFFF, 0x3FFFFFFF, 0x0000003F, 0x00000000, 0x00000000, 0x00001000, 0x3FFFC000, 0x0000FFFF};
uint32_t reduce_final_f256(uint32_t *d)
{
  uint32_t t[9];
  uint32_t cc;
  int i;
  cc = 0;
  for (i = 0; i < 9; i++)
  {
    uint32_t w;
    w = (d[i] - F256[i]) - cc;
    cc = w >> 31;
    t[i] = w & 0x3FFFFFFF;
  }

  cc ^= 1;
  br_ccopy(cc, d, t, sizeof(t));
  return cc;
}

