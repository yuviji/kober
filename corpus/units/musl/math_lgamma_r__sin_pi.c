double floor(double);
double __sin(double, double, int);
double __cos(double, double);
static const double pi = 3.14159265358979311600e+00;
double sin_pi(double x)
{
  int n;
  x = 2.0 * ((x * 0.5) - floor(x * 0.5));
  n = (int) (x * 4.0);
  n = (n + 1) / 2;
  x -= n * 0.5f;
  x *= pi;
  switch (n)
  {
    default:

    case 0:
      return __sin(x, 0.0, 0);

    case 1:
      return __cos(x, 0.0);

    case 2:
      return __sin(-x, 0.0, 0);

    case 3:
      return -__cos(x, 0.0);

  }

}

