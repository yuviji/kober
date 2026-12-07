double _Complex casin(double _Complex);
double _Complex casinh(double _Complex z)
{
  z = casin(((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {-(+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1]), (double) z}}).__z);
  return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1], -((double) z)}}).__z;
}

