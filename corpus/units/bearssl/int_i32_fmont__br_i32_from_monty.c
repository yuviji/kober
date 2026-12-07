typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i32_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
void br_i32_from_monty(uint32_t *x, const uint32_t *m, uint32_t m0i)
{
  size_t len;
  size_t u;
  size_t v;
  len = (m[0] + 31) >> 5;
  for (u = 0; u < len; u++)
  {
    uint32_t f;
    uint64_t cc;
    f = x[1] * m0i;
    cc = 0;
    for (v = 0; v < len; v++)
    {
      uint64_t z;
      z = (((uint64_t) x[v + 1]) + (((uint64_t) f) * ((uint64_t) m[v + 1]))) + cc;
      cc = z >> 32;
      if (v != 0)
      {
        x[v] = (uint32_t) z;
      }
    }

    x[len] = (uint32_t) cc;
  }

  br_i32_sub(x, m, NOT(br_i32_sub(x, m, 0)));
}

