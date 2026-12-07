void sq(long double *hi, long double *lo, long double x)
{
  long double xh;
  long double xl;
  long double xc;
  xc = x * (0x1p32L + 1);
  xh = (x - xc) + xc;
  xl = x - xh;
  *hi = x * x;
  *lo = (((xh * xh) - (*hi)) + ((2 * xh) * xl)) + (xl * xl);
}

