static const double DP1 = 3.14159265160560607910E0;
static const double DP2 = 1.98418714791870343106E-9;
static const double DP3 = 1.14423774522196636802E-17;
double _redupi(double x)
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

