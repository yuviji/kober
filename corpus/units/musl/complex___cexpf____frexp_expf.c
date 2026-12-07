typedef unsigned int uint32_t;
float expf(float);
static const uint32_t k = 235;
static const float kln2 = 162.88958740F;
float __frexp_expf(float x, int *expt)
{
  float exp_x;
  uint32_t hx;
  exp_x = expf(x - kln2);
  do
  {
    hx = ((union 
    {
      float _f;
      uint32_t _i;
    }){exp_x})._i;
  }
  while (0);
  *expt = ((hx >> 23) - (0x7f + 127)) + k;
  do
  {
    exp_x = ((union 
    {
      uint32_t _i;
      float _f;
    }){(hx & 0x7fffff) | ((0x7f + 127) << 23)})._f;
  }
  while (0);
  return exp_x;
}

