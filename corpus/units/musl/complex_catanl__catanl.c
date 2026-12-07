long double atan2l(long double, long double);
long double logl(long double);
static const long double PIL = 3.141592653589793238462643383279502884197169L;
static const long double DP1 = 3.14159265358979323829596852490908531763125L;
static const long double DP2 = 1.6667485837041756656403424829301998703007e-19L;
static const long double DP3 = 1.8830410776607851167459095484560349402753e-39L;
static long double redupil(long double x)
{
  long double t;
  long i;
  t = x / PIL;
  if (t >= 0.0L)
    t += 0.5L;
  else
    t -= 0.5L;
  i = t;
  t = i;
  t = ((x - (t * DP1)) - (t * DP2)) - (t * DP3);
  return t;
}

long double _Complex catanl(long double _Complex z)
{
  long double _Complex w;
  long double a;
  long double t;
  long double x;
  long double x2;
  long double y;
  x = (long double) z;
  y = +((union 
  {
    _Complex long double __z;
    long double __xy[2];
  }){(_Complex long double) z}).__xy[1];
  x2 = x * x;
  a = (1.0L - x2) - (y * y);
  t = atan2l(2.0L * x, a) * 0.5L;
  w = redupil(t);
  t = y - 1.0L;
  a = x2 + (t * t);
  t = y + 1.0L;
  a = (x2 + (t * t)) / a;
  w = ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {w, 0.25L * logl(a)}}).__z;
  return w;
}

