typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned int uint32_t;
inline static uint32_t norm13(uint32_t *d, const uint32_t *w, size_t len)
{
  size_t u;
  uint32_t cc;
  cc = 0;
  for (u = 0; u < len; u++)
  {
    int32_t z;
    z = w[u] + cc;
    d[u] = z & 0x1FFF;
    cc = (*((int32_t *) (&z))) >> 13;
  }

  return cc;
}

void reduce_f256(uint32_t *d)
{
  uint32_t x;
  x = d[19] >> 9;
  d[19] &= 0x01FF;
  d[17] += x << 3;
  d[14] -= x << 10;
  d[7] -= x << 5;
  d[0] += x;
  norm13(d, d, 20);
}

