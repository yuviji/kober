double _Complex cexp(double _Complex);
double _Complex clog(double _Complex);
double _Complex cpow(double _Complex z, double _Complex c)
{
  return cexp(c * clog(z));
}

