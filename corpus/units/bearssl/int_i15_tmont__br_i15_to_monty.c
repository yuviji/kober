typedef unsigned short uint16_t;
void br_i15_muladd_small(uint16_t *x, uint16_t z, const uint16_t *m);
void br_i15_to_monty(uint16_t *x, const uint16_t *m)
{
  unsigned int k;
  for (k = (m[0] + 15) >> 4; k > 0; k--)
  {
    br_i15_muladd_small(x, 0, m);
  }

}

