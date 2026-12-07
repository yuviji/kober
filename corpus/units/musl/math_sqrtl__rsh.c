typedef unsigned long uint64_t;
typedef struct 
{
  uint64_t hi;
  uint64_t lo;
} u128;
u128 rsh(u128 a, int n)
{
  if (n == 0)
    return a;
  if (n >= 64)
  {
    a.lo = a.hi >> (n - 64);
    a.hi = 0;
  }
  else
  {
    a.lo = (a.lo >> n) | (a.hi << (64 - n));
    a.hi = a.hi >> n;
  }
  return a;
}

