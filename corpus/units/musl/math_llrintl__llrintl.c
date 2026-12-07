int feclearexcept(int);
int fetestexcept(int);
long double rintl(long double);
long long llrintl(long double x)
{
  #pragma STDC FENV_ACCESS ON
  int e;
  e = fetestexcept(32);
  x = rintl(x);
  if ((!e) && ((x > 0x7fffffffffffffffLL) || (x < ((-0x7fffffffffffffffLL) - 1))))
    feclearexcept(32);
  return x;
}

