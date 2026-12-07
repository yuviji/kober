typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
void cswap(uint16_t *a, uint16_t *b, uint32_t ctl)
{
  int i;
  ctl = -ctl;
  for (i = 0; i < 18; i++)
  {
    uint32_t aw;
    uint32_t bw;
    uint32_t tw;
    aw = a[i];
    bw = b[i];
    tw = ctl & (aw ^ bw);
    a[i] = aw ^ tw;
    b[i] = bw ^ tw;
  }

}

