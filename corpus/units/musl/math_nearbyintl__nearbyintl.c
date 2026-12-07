long double rintl(long double);
int feclearexcept(int);
int fetestexcept(int);
long double nearbyintl(long double x)
{
  #pragma STDC FENV_ACCESS ON
  int e;
  e = fetestexcept(32);
  x = rintl(x);
  if (!e)
    feclearexcept(32);
  return x;
}

