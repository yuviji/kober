typedef unsigned long size_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_from_monty(uint16_t *x, const uint16_t *m, uint16_t m0i)
{
  size_t len;
  size_t u;
  size_t v;
  len = (m[0] + 15) >> 4;
  for (u = 0; u < len; u++)
  {
    uint32_t f;
    uint32_t cc;
    f = (((uint32_t) x[1]) * ((uint32_t) m0i)) & 0x7FFF;
    cc = 0;
    for (v = 0; v < len; v++)
    {
      uint32_t z;
      z = (((uint32_t) x[v + 1]) + (((uint32_t) f) * ((uint32_t) m[v + 1]))) + cc;
      cc = z >> 15;
      if (v != 0)
      {
        x[v] = z & 0x7FFF;
      }
    }

    x[len] = cc;
  }

  br_i15_sub(x, m, NOT(br_i15_sub(x, m, 0)));
}

