typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double cos(double);
double exp(double);
double sin(double);
static const uint32_t k = 1799;
static const double kln2 = 1246.97177782734161156;
static double __frexp_exp(double x, int *expt)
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

double _Complex __ldexp_cexp(double _Complex z, int expt)
{
  double x;
  double y;
  double exp_x;
  double scale1;
  double scale2;
  int ex_expt;
  int half_expt;
  x = (double) z;
  y = +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1];
  exp_x = __frexp_exp(x, &ex_expt);
  expt += ex_expt;
  half_expt = expt / 2;
  do
  {
    scale1 = ((union 
    {
      uint64_t _i;
      double _f;
    }){(((uint64_t) ((0x3ff + half_expt) << 20)) << 32) | ((uint32_t) 0)})._f;
  }
  while (0);
  half_expt = expt - half_expt;
  do
  {
    scale2 = ((union 
    {
      uint64_t _i;
      double _f;
    }){(((uint64_t) ((0x3ff + half_expt) << 20)) << 32) | ((uint32_t) 0)})._f;
  }
  while (0);
  return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {((cos(y) * exp_x) * scale1) * scale2, ((sin(y) * exp_x) * scale1) * scale2}}).__z;
}

