float _Complex casinf(float _Complex);
static const float float_pi_2 = 1.57079632679489661923;
float _Complex cacosf(float _Complex z)
{
  z = casinf(z);
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {float_pi_2 - ((float) z), -(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1])}}).__z;
}

