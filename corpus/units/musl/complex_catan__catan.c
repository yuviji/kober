double atan2(double, double);
double log(double);
static const double DP1 = 3.14159265160560607910E0;
static const double DP2 = 1.98418714791870343106E-9;
static const double DP3 = 1.14423774522196636802E-17;
static double _redupi(double x)
{
  double t;
  long i;
  t = x / 3.14159265358979323846;
  if (t >= 0.0)
    t += 0.5;
  else
    t -= 0.5;
  i = t;
  t = i;
  t = ((x - (t * DP1)) - (t * DP2)) - (t * DP3);
  return t;
}

double _Complex catan(double _Complex z)
{
  double _Complex w;
  double a;
  double t;
  double x;
  double x2;
  double y;
  x = (double) z;
  y = +((union 
  {
    _Complex double __z;
    double __xy[2];
  }){(_Complex double) z}).__xy[1];
  x2 = x * x;
  a = (1.0 - x2) - (y * y);
  t = 0.5 * atan2(2.0 * x, a);
  w = _redupi(t);
  t = y - 1.0;
  a = x2 + (t * t);
  t = y + 1.0;
  a = (x2 + (t * t)) / a;
  w = ((union 
  {
    _Complex double __z;
    double __xy[2];
  }){.__xy = {w, 0.25 * log(a)}}).__z;
  return w;
}

