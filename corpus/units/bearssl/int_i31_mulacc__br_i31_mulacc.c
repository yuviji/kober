typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void br_i31_mulacc(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  size_t alen;
  size_t blen;
  size_t u;
  uint32_t dl;
  uint32_t dh;
  alen = (a[0] + 31) >> 5;
  blen = (b[0] + 31) >> 5;
  dl = (a[0] & 31) + (b[0] & 31);
  dh = (a[0] >> 5) + (b[0] >> 5);
  d[0] = ((dh << 5) + dl) + ((~((uint32_t) (dl - 31))) >> 31);
  for (u = 0; u < blen; u++)
  {
    uint32_t f;
    size_t v;
    uint64_t cc;
    f = b[1 + u];
    cc = 0;
    for (v = 0; v < alen; v++)
    {
      uint64_t z;
      z = (((uint64_t) d[(1 + u) + v]) + (((uint64_t) f) * ((uint64_t) a[1 + v]))) + cc;
      cc = z >> 31;
      d[(1 + u) + v] = ((uint32_t) z) & 0x7FFFFFFF;
    }

    d[(1 + u) + alen] = (uint32_t) cc;
  }

}

