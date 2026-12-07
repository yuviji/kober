int feclearexcept(int);
int fetestexcept(int);
float rintf(float);
float nearbyintf(float x)
{
  int e;
  e = fetestexcept(32);
  x = rintf(x);
  if (!e)
    feclearexcept(32);
  return x;
}

