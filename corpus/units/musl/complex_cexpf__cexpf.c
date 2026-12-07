typedef unsigned int uint32_t;
float cosf(float);
float expf(float);
float sinf(float);
float _Complex __ldexp_cexpf(float _Complex, int);
static const uint32_t exp_ovfl = 0x42b17218;
static const uint32_t cexp_ovfl = 0x43400074;
float _Complex cexpf(float _Complex z)
{
  float x;
  float y;
  float exp_x;
  uint32_t hx;
  uint32_t hy;
  x = (float) z;
  y = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  do
  {
    hy = ((union 
    {
      float _f;
      uint32_t _i;
    }){y})._i;
  }
  while (0);
  hy &= 0x7fffffff;
  if (hy == 0)
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {expf(x), y}}).__z;
  do
  {
    hx = ((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i;
  }
  while (0);
  if ((hx & 0x7fffffff) == 0)
    return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {cosf(y), sinf(y)}}).__z;
  if (hy >= 0x7f800000)
  {
    if ((hx & 0x7fffffff) != 0x7f800000)
    {
      return ((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {y - y, y - y}}).__z;
    }
    else
      if (hx & 0x80000000)
    {
      return ((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {0.0, 0.0}}).__z;
    }
    else
    {
      return ((union 
      {
        _Complex float __z;
        float __xy[2];
      }){.__xy = {x, y - y}}).__z;
    }
  }
  if ((hx >= exp_ovfl) && (hx <= cexp_ovfl))
  {
    return __ldexp_cexpf(z, 0);
  }
  else
  {
    exp_x = expf(x);
    return ((union 
    {
      _Complex float __z;
      float __xy[2];
    }){.__xy = {exp_x * cosf(y), exp_x * sinf(y)}}).__z;
  }
}

