float _Complex cexpf(float _Complex);
float _Complex clogf(float _Complex);
float _Complex cpowf(float _Complex z, float _Complex c)
{
  return cexpf(c * clogf(z));
}

