typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t hi;
  uint64_t lo;
} u128;
u128 mul64_128(uint64_t a, uint64_t b)
{
  u128 r;
  uint64_t ahi = a >> 32;
  uint64_t alo = a & 0xffffffff;
  uint64_t bhi = b >> 32;
  uint64_t blo = b & 0xffffffff;
  uint64_t lo1 = (((ahi * blo) & 0xffffffff) + ((alo * bhi) & 0xffffffff)) + ((alo * blo) >> 32);
  uint64_t lo2 = (alo * blo) & 0xffffffff;
  r.hi = (((ahi * bhi) + ((ahi * blo) >> 32)) + ((alo * bhi) >> 32)) + (lo1 >> 32);
  r.lo = (lo1 << 32) + lo2;
  return r;
}

