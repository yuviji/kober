long double _Complex casinl(long double _Complex);
long double _Complex cacosl(long double _Complex z)
{
  z = casinl(z);
  return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {1.57079632679489661923132169163975144L - ((long double) z), -(+((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1])}}).__z;
}

