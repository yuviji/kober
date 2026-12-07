long double _Complex cexpl(long double _Complex);
long double _Complex clogl(long double _Complex);
long double _Complex cpowl(long double _Complex z, long double _Complex c)
{
  return cexpl(c * clogl(z));
}

