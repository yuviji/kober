typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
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

uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i)
{
  size_t len;
  size_t len4;
  size_t u;
  size_t v;
  uint64_t dh;
  len = (m[0] + 31) >> 5;
  len4 = len & (~((size_t) 3));
  br_i31_zero(d, m[0]);
  dh = 0;
  for (u = 0; u < len; u++)
  {
    uint32_t f;
    uint32_t xu;
    uint64_t r;
    uint64_t zh;
    xu = x[u + 1];
    f = (((uint32_t) (d[1] + ((((uint32_t) x[u + 1]) * ((uint32_t) y[1])) & ((uint32_t) 0x7FFFFFFF)))) * ((uint32_t) m0i)) & ((uint32_t) 0x7FFFFFFF);
    r = 0;
    for (v = 0; v < len4; v += 4)
    {
      uint64_t z;
      z = ((((uint64_t) d[v + 1]) + (((uint64_t) xu) * ((uint64_t) y[v + 1]))) + (((uint64_t) f) * ((uint64_t) m[v + 1]))) + r;
      r = z >> 31;
      d[v + 0] = ((uint32_t) z) & 0x7FFFFFFF;
      z = ((((uint64_t) d[v + 2]) + (((uint64_t) xu) * ((uint64_t) y[v + 2]))) + (((uint64_t) f) * ((uint64_t) m[v + 2]))) + r;
      r = z >> 31;
      d[v + 1] = ((uint32_t) z) & 0x7FFFFFFF;
      z = ((((uint64_t) d[v + 3]) + (((uint64_t) xu) * ((uint64_t) y[v + 3]))) + (((uint64_t) f) * ((uint64_t) m[v + 3]))) + r;
      r = z >> 31;
      d[v + 2] = ((uint32_t) z) & 0x7FFFFFFF;
      z = ((((uint64_t) d[v + 4]) + (((uint64_t) xu) * ((uint64_t) y[v + 4]))) + (((uint64_t) f) * ((uint64_t) m[v + 4]))) + r;
      r = z >> 31;
      d[v + 3] = ((uint32_t) z) & 0x7FFFFFFF;
    }

    for (; v < len; v++)
    {
      uint64_t z;
      z = ((((uint64_t) d[v + 1]) + (((uint64_t) xu) * ((uint64_t) y[v + 1]))) + (((uint64_t) f) * ((uint64_t) m[v + 1]))) + r;
      r = z >> 31;
      d[v] = ((uint32_t) z) & 0x7FFFFFFF;
    }

    zh = dh + r;
    d[len] = ((uint32_t) zh) & 0x7FFFFFFF;
    dh = zh >> 31;
  }

  d[0] = m[0];
  br_i31_sub(d, m, NEQ(dh, 0) | NOT(br_i31_sub(d, m, 0)));
}

