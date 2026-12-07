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

uint32_t br_i32_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
inline static void br_i32_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i32_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i)
{
  size_t len;
  size_t u;
  size_t v;
  uint64_t dh;
  len = (m[0] + 31) >> 5;
  br_i32_zero(d, m[0]);
  dh = 0;
  for (u = 0; u < len; u++)
  {
    uint32_t f;
    uint32_t xu;
    uint64_t r1;
    uint64_t r2;
    uint64_t zh;
    xu = x[u + 1];
    f = (d[1] + (x[u + 1] * y[1])) * m0i;
    r1 = 0;
    r2 = 0;
    for (v = 0; v < len; v++)
    {
      uint64_t z;
      uint32_t t;
      z = (((uint64_t) d[v + 1]) + (((uint64_t) xu) * ((uint64_t) y[v + 1]))) + r1;
      r1 = z >> 32;
      t = (uint32_t) z;
      z = (((uint64_t) t) + (((uint64_t) f) * ((uint64_t) m[v + 1]))) + r2;
      r2 = z >> 32;
      if (v != 0)
      {
        d[v] = (uint32_t) z;
      }
    }

    zh = (dh + r1) + r2;
    d[len] = (uint32_t) zh;
    dh = zh >> 32;
  }

  br_i32_sub(d, m, NEQ(dh, 0) | NOT(br_i32_sub(d, m, 0)));
}

