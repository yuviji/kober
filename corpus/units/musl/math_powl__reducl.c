long double floorl(long double);
long double reducl(long double x)
{
  long double t;
  t = x * 32;
  t = floorl(t);
  t = t / 32;
  return t;
}

