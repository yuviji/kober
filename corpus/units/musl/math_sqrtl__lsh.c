typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t hi;
  uint64_t lo;
} u128;
u128 lsh(u128 a, int n)
{
  if (n == 0)
    return a;
  if (n >= 64)
  {
    a.hi = a.lo << (n - 64);
    a.lo = 0;
  }
  else
  {
    a.hi = (a.hi << n) | (a.lo >> (64 - n));
    a.lo = a.lo << n;
  }
  return a;
}

