typedef unsigned int uint32_t;
void cswap(uint32_t *a, uint32_t *b, uint32_t ctl)
{
  int i;
  ctl = -ctl;
  for (i = 0; i < 10; i++)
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

