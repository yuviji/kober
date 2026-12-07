double floor(double);
double __sin(double, double, int);
double __cos(double, double);
static const double pi = 3.141592653589793238462643383279502884;
double sinpi(double x)
{
  int n;
  x = x * 0.5;
  x = 2 * (x - floor(x));
  n = 4 * x;
  n = (n + 1) / 2;
  x -= n * 0.5;
  x *= pi;
  switch (n)
  {
    default:

    case 0:
      return __sin(x, 0, 0);

    case 1:
      return __cos(x, 0);

    case 2:
      return __sin(-x, 0, 0);

    case 3:
      return -__cos(x, 0);

  }

}

