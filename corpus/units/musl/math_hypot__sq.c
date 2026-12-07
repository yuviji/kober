typedef double double_t;
void sq(double_t *hi, double_t *lo, double x)
{
  double_t xh;
  double_t xl;
  double_t xc;
  xc = ((double_t) x) * (0x1p27 + 1);
  xh = (x - xc) + xc;
  xl = x - xh;
  *hi = ((double_t) x) * x;
  *lo = (((xh * xh) - (*hi)) + ((2 * xh) * xl)) + (xl * xl);
}

