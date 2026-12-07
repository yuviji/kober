typedef unsigned int uint32_t;
float cosf(float);
float expf(float);
float sinf(float);
static const uint32_t k = 235;
static const float kln2 = 162.88958740F;
static float __frexp_expf(float x, int *expt)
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

float _Complex __ldexp_cexpf(float _Complex z, int expt)
{
  float x;
  float y;
  float exp_x;
  float scale1;
  float scale2;
  int ex_expt;
  int half_expt;
  x = (float) z;
  y = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  exp_x = __frexp_expf(x, &ex_expt);
  expt += ex_expt;
  half_expt = expt / 2;
  do
  {
    scale1 = ((union 
    {
      uint32_t _i;
      float _f;
    }){(0x7f + half_expt) << 23})._f;
  }
  while (0);
  half_expt = expt - half_expt;
  do
  {
    scale2 = ((union 
    {
      uint32_t _i;
      float _f;
    }){(0x7f + half_expt) << 23})._f;
  }
  while (0);
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {((cosf(y) * exp_x) * scale1) * scale2, ((sinf(y) * exp_x) * scale1) * scale2}}).__z;
}

