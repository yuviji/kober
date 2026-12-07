typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double exp(double);
static const int k = 2043;
static const double kln2 = 0x1.62066151add8bp+10;
double __expo2(double x, double sign)
{
  double scale;
  do
  {
    scale = ((union 
    {
      uint64_t _i;
      double _f;
    }){(((uint64_t) (((uint32_t) (0x3ff + (k / 2))) << 20)) << 32) | ((uint32_t) 0)})._f;
  }
  while (0);
  return (exp(x - kln2) * (sign * scale)) * scale;
}

