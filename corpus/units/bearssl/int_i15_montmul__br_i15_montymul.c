typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t NEQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return (q | (-q)) >> 31;
}

inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i)
{
  size_t len;
  size_t len4;
  size_t u;
  size_t v;
  uint32_t dh;
  len = (m[0] + 15) >> 4;
  len4 = len & (~((size_t) 3));
  br_i15_zero(d, m[0]);
  dh = 0;
  for (u = 0; u < len; u++)
  {
    uint32_t f;
    uint32_t xu;
    uint32_t r;
    uint32_t zh;
    xu = x[u + 1];
    f = (((uint32_t) ((d[1] + (((uint32_t) x[u + 1]) * ((uint32_t) y[1]))) & 0x7FFF)) * ((uint32_t) m0i)) & 0x7FFF;
    r = 0;
    for (v = 0; v < len4; v += 4)
    {
      uint32_t z;
      z = ((d[v + 1] + (((uint32_t) xu) * ((uint32_t) y[v + 1]))) + (((uint32_t) f) * ((uint32_t) m[v + 1]))) + r;
      r = z >> 15;
      d[v + 0] = z & 0x7FFF;
      z = ((d[v + 2] + (((uint32_t) xu) * ((uint32_t) y[v + 2]))) + (((uint32_t) f) * ((uint32_t) m[v + 2]))) + r;
      r = z >> 15;
      d[v + 1] = z & 0x7FFF;
      z = ((d[v + 3] + (((uint32_t) xu) * ((uint32_t) y[v + 3]))) + (((uint32_t) f) * ((uint32_t) m[v + 3]))) + r;
      r = z >> 15;
      d[v + 2] = z & 0x7FFF;
      z = ((d[v + 4] + (((uint32_t) xu) * ((uint32_t) y[v + 4]))) + (((uint32_t) f) * ((uint32_t) m[v + 4]))) + r;
      r = z >> 15;
      d[v + 3] = z & 0x7FFF;
    }

    for (; v < len; v++)
    {
      uint32_t z;
      z = ((d[v + 1] + (((uint32_t) xu) * ((uint32_t) y[v + 1]))) + (((uint32_t) f) * ((uint32_t) m[v + 1]))) + r;
      r = z >> 15;
      d[v + 0] = z & 0x7FFF;
    }

    zh = dh + r;
    d[len] = zh & 0x7FFF;
    dh = zh >> 15;
  }

  d[0] = m[0];
  br_i15_sub(d, m, NEQ(dh, 0) | NOT(br_i15_sub(d, m, 0)));
}

