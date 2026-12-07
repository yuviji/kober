float _Complex casinf(float _Complex);
float _Complex casinhf(float _Complex z)
{
  z = casinf(((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {-(+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1]), (float) z}}).__z);
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {+((union 
  {
    _Complex float __z;
    float __xy[2];
  }){(_Complex float) z}).__xy[1], -((float) z)}}).__z;
}

