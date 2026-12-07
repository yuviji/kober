long double _Complex clogl(long double _Complex);
long double _Complex csqrtl(long double _Complex);
long double _Complex casinl(long double _Complex z)
{
  long double _Complex w;
  long double x;
  long double y;
  x = (long double) z;
  y = +((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1];
  w = ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {1.0 - ((x - y) * (x + y)), ((-2.0) * x) * y}}).__z;
  long double _Complex r = clogl(((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {-y, x}}).__z + csqrtl(w));
  return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) r}).__xy[1], -((long double) r)}}).__z;
}

