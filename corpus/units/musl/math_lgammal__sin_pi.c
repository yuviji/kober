long double floorl(long double);
long double __sinl(long double, long double, int);
long double __cosl(long double, long double);
static const long double pi = 3.14159265358979323846264L;
long double sin_pi(long double x)
{
  int n;
  x *= 0.5;
  x = 2.0 * (x - floorl(x));
  n = (int) (x * 4.0);
  n = (n + 1) / 2;
  x -= n * 0.5f;
  x *= pi;
  switch (n)
  {
    default:

    case 0:
      return __sinl(x, 0.0, 0);

    case 1:
      return __cosl(x, 0.0);

    case 2:
      return __sinl(-x, 0.0, 0);

    case 3:
      return -__cosl(x, 0.0);

  }

}

