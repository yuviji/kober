typedef unsigned long uint64_t;
uint64_t mul64(uint64_t a, uint64_t b)
{
  uint64_t ahi = a >> 32;
  uint64_t alo = a & 0xffffffff;
  uint64_t bhi = b >> 32;
  uint64_t blo = b & 0xffffffff;
  return ((ahi * bhi) + ((ahi * blo) >> 32)) + ((alo * bhi) >> 32);
}

