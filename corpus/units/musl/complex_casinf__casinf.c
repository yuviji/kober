float _Complex clogf(float _Complex);
float _Complex csqrtf(float _Complex);
float _Complex casinf(float _Complex z)
{
  float _Complex w;
  float x;
  float y;
  x = (float) z;
  y = +((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1];
  w = ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {1.0 - ((x - y) * (x + y)), ((-2.0) * x) * y}}).__z;
  float _Complex r = clogf(((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {-y, x}}).__z + csqrtf(w));
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) r}).__xy[1], -((float) r)}}).__z;
}

