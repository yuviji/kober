typedef unsigned long size_t;
typedef unsigned int uint32_t;
void finish_mod(uint32_t *a, size_t len, const uint32_t *m, uint32_t neg)
{
  size_t k;
  uint32_t cc;
  uint32_t xm;
  uint32_t ym;
  cc = 0;
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    uint32_t mw;
    aw = a[k];
    mw = m[k];
    cc = ((aw - mw) - cc) >> 31;
  }

  xm = (-neg) >> 1;
  ym = -(neg | (1 - cc));
  cc = neg;
  for (k = 0; k < len; k++)
  {
    uint32_t aw;
    uint32_t mw;
    aw = a[k];
    mw = (m[k] ^ xm) & ym;
    aw = (aw - mw) - cc;
    a[k] = aw & 0x7FFFFFFF;
    cc = aw >> 31;
  }

}

