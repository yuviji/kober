long double expl(long double);
long double powl(long double, long double);
long double __polevll(long double, const long double *, int);
static const long double STIR[9] = {7.147391378143610789273E-4L, -2.363848809501759061727E-5L, -5.950237554056330156018E-4L, 6.989332260623193171870E-5L, 7.840334842744753003862E-4L, -2.294719747873185405699E-4L, -2.681327161876304418288E-3L, 3.472222222230075327854E-3L, 8.333333333333331800504E-2L};
static const long double SQTPI = 2.50662827463100050242E0L;
long double stirf(long double x)
{
  long double y;
  long double w;
  long double v;
  w = 1.0 / x;
  if (x > 1024.0)
    w = (((((((((((6.97281375836585777429E-5L * w) + 7.84039221720066627474E-4L) * w) - 2.29472093621399176955E-4L) * w) - 2.68132716049382716049E-3L) * w) + 3.47222222222222222222E-3L) * w) + 8.33333333333333333333E-2L) * w) + 1.0;
  else
    w = 1.0 + (w * __polevll(w, STIR, 8));
  y = expl(x);
  if (x > 1024.0L)
  {
    v = powl(x, (0.5L * x) - 0.25L);
    y = v * (v / y);
  }
  else
  {
    y = powl(x, x - 0.5L) / y;
  }
  y = (SQTPI * y) * w;
  return y;
}

