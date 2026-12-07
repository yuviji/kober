double _Complex clog(double _Complex);
double _Complex csqrt(double _Complex);
double _Complex casin(double _Complex z)
{
  double _Complex w;
  double x;
  double y;
  x = (double) z;
  y = +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1];
  w = ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {1.0 - ((x - y) * (x + y)), ((-2.0) * x) * y}}).__z;
  double _Complex r = clog(((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {-y, x}}).__z + csqrt(w));
  return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {+((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) r}).__xy[1], -((double) r)}}).__z;
}

