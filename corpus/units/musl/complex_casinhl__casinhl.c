long double _Complex casinl(long double _Complex);
long double _Complex casinhl(long double _Complex z)
{
  z = casinl(((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {-(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1]), (long double) z}}).__z);
  return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1], -((long double) z)}}).__z;
}

