int feclearexcept(int);
int fetestexcept(int);
float rintf(float);
float nearbyintf(float x)
{
  #pragma STDC FENV_ACCESS ON
  int e;
  e = fetestexcept(32);
  x = rintf(x);
  if (!e)
    feclearexcept(32);
  return x;
}

