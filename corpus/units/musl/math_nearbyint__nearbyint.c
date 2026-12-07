int feclearexcept(int);
int fetestexcept(int);
double rint(double);
double nearbyint(double x)
{
  #pragma STDC FENV_ACCESS ON
  int e;
  e = fetestexcept(32);
  x = rint(x);
  if (!e)
    feclearexcept(32);
  return x;
}

