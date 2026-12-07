long double cabsl(long double _Complex);
long double cargl(long double _Complex);
long double logl(long double);
long double _Complex clogl(long double _Complex z)
{
  long double r;
  long double phi;
  r = cabsl(z);
  phi = cargl(z);
  return ((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){.__xy = {logl(r), phi}}).__z;
}

