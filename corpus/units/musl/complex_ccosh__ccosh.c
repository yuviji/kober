typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double copysign(double, double);
double cos(double);
double cosh(double);
double exp(double);
double fabs(double);
double sin(double);
double sinh(double);
double _Complex __ldexp_cexp(double _Complex, int);
static const double huge = 0x1p1023;
double _Complex ccosh(double _Complex z)
{
  double x;
  double y;
  double h;
  int32_t hx;
  int32_t hy;
  int32_t ix;
  int32_t iy;
  int32_t lx;
  int32_t ly;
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
    }){x})._i;
    hx = __u >> 32;
    lx = (uint32_t) __u;
  }
  while (0);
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
  ix = 0x7fffffff & hx;
  iy = 0x7fffffff & hy;
  if ((ix < 0x7ff00000) && (iy < 0x7ff00000))
  {
    if ((iy | ly) == 0)
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {cosh(x), x * y}}).__z;
    if (ix < 0x40360000)
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {cosh(x) * cos(y), sinh(x) * sin(y)}}).__z;
    if (ix < 0x40862e42)
    {
      h = exp(fabs(x)) * 0.5;
      return ((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {h * cos(y), copysign(h, x) * sin(y)}}).__z;
    }
    else
      if (ix < 0x4096bbaa)
    {
      z = __ldexp_cexp(((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {fabs(x), y}}).__z, -1);
      return ((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {(double) z, (+((union 
      {
        _Complex double __z;
        double __xy[2];
      }){(_Complex double) z}).__xy[1]) * copysign(1, x)}}).__z;
    }
    else
    {
      h = huge * x;
      return ((union 
      {
        _Complex double __z;
        double __xy[2];
      }){.__xy = {(h * h) * cos(y), h * sin(y)}}).__z;
    }
  }
  if (((ix | lx) == 0) && (iy >= 0x7ff00000))
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {y - y, copysign(0, x * (y - y))}}).__z;
  if (((iy | ly) == 0) && (ix >= 0x7ff00000))
  {
    if (((hx & 0xfffff) | lx) == 0)
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {x * x, copysign(0, x) * y}}).__z;
    return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {x * x, copysign(0, (x + x) * y)}}).__z;
  }
  if ((ix < 0x7ff00000) && (iy >= 0x7ff00000))
    return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {y - y, x * (y - y)}}).__z;
  if ((ix >= 0x7ff00000) && (((hx & 0xfffff) | lx) == 0))
  {
    if (iy >= 0x7ff00000)
      return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {x * x, x * (y - y)}}).__z;
    return ((union 
    {
      _Complex double __z;
      double __xy[2];
    }){.__xy = {(x * x) * cos(y), x * sin(y)}}).__z;
  }
  return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {(x * x) * (y - y), (x + x) * (y - y)}}).__z;
}

