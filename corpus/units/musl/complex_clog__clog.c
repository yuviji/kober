double cabs(double _Complex);
double carg(double _Complex);
double log(double);
double _Complex clog(double _Complex z)
{
  double r;
  double phi;
  r = cabs(z);
  phi = carg(z);
  return ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {log(r), phi}}).__z;
}

