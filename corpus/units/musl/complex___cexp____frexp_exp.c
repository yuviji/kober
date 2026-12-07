typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double exp(double);
static const uint32_t k = 1799;
static const double kln2 = 1246.97177782734161156;
double __frexp_exp(double x, int *expt)
{
  double exp_x;
  uint32_t hx;
  exp_x = exp(x - kln2);
  do
  {
    hx = ((union 
    {
      double _f;
      uint64_t _i;
    }){exp_x})._i >> 32;
  }
  while (0);
  *expt = ((hx >> 20) - (0x3ff + 1023)) + k;
  do
  {
    exp_x = ((union 
    {
      uint64_t _i;
      double _f;
    }){(((uint64_t) ((hx & 0xfffff) | ((0x3ff + 1023) << 20))) << 32) | ((uint32_t) ((uint32_t) ((union 
    {
      double _f;
      uint64_t _i;
    }){exp_x})._i))})._f;
  }
  while (0);
  return exp_x;
}

