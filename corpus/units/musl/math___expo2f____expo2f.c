typedef unsigned int uint32_t;
float expf(float);
static const int k = 235;
static const float kln2 = 0x1.45c778p+7f;
float __expo2f(float x, float sign)
{
  float scale;
  do
  {
    scale = ((union 
    {
      uint32_t _i;
      float _f;
    }){((uint32_t) (0x7f + (k / 2))) << 23})._f;
  }
  while (0);
  return (expf(x - kln2) * (sign * scale)) * scale;
}

