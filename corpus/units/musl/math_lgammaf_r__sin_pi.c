typedef double double_t;
float floorf(float);
float __sindf(double);
float __cosdf(double);
float sin_pi(float x)
{
  double_t y;
  int n;
  x = 2 * ((x * 0.5f) - floorf(x * 0.5f));
  n = (int) (x * 4);
  n = (n + 1) / 2;
  y = x - (n * 0.5f);
  y *= 3.14159265358979323846;
  switch (n)
  {
    default:

    case 0:
      return __sindf(y);

    case 1:
      return __cosdf(y);

    case 2:
      return __sindf(-y);

    case 3:
      return -__cosdf(y);

  }

}

