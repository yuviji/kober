typedef unsigned long size_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
void cond_negate(uint16_t *a, size_t len, uint32_t ctl)
{
  size_t k;
  uint32_t cc;
  uint32_t xm;
  cc = ctl;
  xm = 0x7FFF & (-ctl);
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    aw = a[k];
    aw = (aw ^ xm) + cc;
    a[k] = aw & 0x7FFF;
    cc = (aw >> 15) & 1;
  }

}

