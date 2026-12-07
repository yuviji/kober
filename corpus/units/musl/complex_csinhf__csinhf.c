typedef int int32_t;
typedef unsigned int uint32_t;
float copysignf(float, float);
float cosf(float);
float coshf(float);
float expf(float);
float fabsf(float);
float sinf(float);
float sinhf(float);
float _Complex __ldexp_cexpf(float _Complex, int);
static const float huge = 0x1p127;
float _Complex csinhf(float _Complex z)
{
  float x;
  float y;
  float h;
  int32_t hx;
  int32_t hy;
  int32_t ix;
  int32_t iy;
  x = (float) z;
  y = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  do
  {
    hx = ((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i;
  }
  while (0);
  do
  {
    hy = ((union 
    {
      float _f;
      uint32_t _i;
    }){y})._i;
  }
  while (0);
  ix = 0x7fffffff & hx;
  iy = 0x7fffffff & hy;
  if ((ix < 0x7f800000) && (iy < 0x7f800000))
  {
    if (iy == 0)
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {sinhf(x), y}}).__z;
    if (ix < 0x41100000)
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {sinhf(x) * cosf(y), coshf(x) * sinf(y)}}).__z;
    if (ix < 0x42b17218)
    {
      h = expf(fabsf(x)) * 0.5f;
      return ((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {copysignf(h, x) * cosf(y), h * sinf(y)}}).__z;
    }
    else
      if (ix < 0x4340b1e7)
    {
      z = __ldexp_cexpf(((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {fabsf(x), y}}).__z, -1);
      return ((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {((float) z) * copysignf(1, x), +((union 
      {
        _Complex float __z;
        float __xy[2];
      }){(_Complex float) z}).__xy[1]}}).__z;
    }
    else
    {
      h = huge * x;
      return ((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {h * cosf(y), (h * h) * sinf(y)}}).__z;
    }
  }
  if ((ix == 0) && (iy >= 0x7f800000))
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {copysignf(0, x * (y - y)), y - y}}).__z;
  if ((iy == 0) && (ix >= 0x7f800000))
  {
    if ((hx & 0x7fffff) == 0)
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {x, y}}).__z;
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {x, copysignf(0, y)}}).__z;
  }
  if ((ix < 0x7f800000) && (iy >= 0x7f800000))
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {y - y, x * (y - y)}}).__z;
  if ((ix >= 0x7f800000) && ((hx & 0x7fffff) == 0))
  {
    if (iy >= 0x7f800000)
      return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {x * x, x * (y - y)}}).__z;
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {x * cosf(y), __builtin_inff() * sinf(y)}}).__z;
  }
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {(x * x) * (y - y), (x + x) * (y - y)}}).__z;
}

