typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double cos(double);
double exp(double);
double sin(double);
double _Complex __ldexp_cexp(double _Complex, int);
static const uint32_t exp_ovfl = 0x40862e42;
static const uint32_t cexp_ovfl = 0x4096b8e4;
double _Complex cexp(double _Complex z)
{
  double x;
  double y;
  double exp_x;
  uint32_t hx;
  uint32_t hy;
  uint32_t lx;
  uint32_t ly;
  x = (double) z;
  y = +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1];
  do
  {
    uint64_t __u = ((union 
    {
      double _f;
      uint64_t _i;
    }){y})._i;
    hy = __u >> 32;
    ly = (uint32_t) __u;
  }
  while (0);
  hy &= 0x7fffffff;
  if ((hy | ly) == 0)
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {exp(x), y}}).__z;
  do
  {
    uint64_t __u = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i;
    hx = __u >> 32;
    lx = (uint32_t) __u;
  }
  while (0);
  if (((hx & 0x7fffffff) | lx) == 0)
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {cos(y), sin(y)}}).__z;
  if (hy >= 0x7ff00000)
  {
    if ((lx != 0) || ((hx & 0x7fffffff) != 0x7ff00000))
    {
      return ((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {y - y, y - y}}).__z;
    }
    else
      if (hx & 0x80000000)
    {
      return ((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {0.0, 0.0}}).__z;
    }
    else
    {
      return ((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {x, y - y}}).__z;
    }
  }
  if ((hx >= exp_ovfl) && (hx <= cexp_ovfl))
  {
    return __ldexp_cexp(z, 0);
  }
  else
  {
    exp_x = exp(x);
    return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {exp_x * cos(y), exp_x * sin(y)}}).__z;
  }
}

