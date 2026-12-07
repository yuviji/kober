typedef unsigned long uint64_t;
struct num
{
  uint64_t m;
  int e;
  int sign;
};
struct num normalize(double x)
{
  uint64_t ix = ((union 
  {
    double f;
    uint64_t i;
  }){x}).i;
  int e = ix >> 52;
  int sign = e & 0x800;
  e &= 0x7ff;
  if (!e)
  {
    ix = ((union 
    {
      double f;
      uint64_t i;
    }){x * 0x1p63}).i;
    e = (ix >> 52) & 0x7ff;
    e = (e) ? (e - 63) : (0x800);
  }
  ix &= (1ull << 52) - 1;
  ix |= 1ull << 52;
  ix <<= 1;
  e -= (0x3ff + 52) + 1;
  return (struct num){ix, e, sign};
}

