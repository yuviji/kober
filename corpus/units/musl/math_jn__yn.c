typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
double cos(double);
double sin(double);
double sqrt(double);
double y0(double);
double y1(double);
static const double invsqrtpi = 5.64189583547756279280e-01;
double yn(int n, double x)
{
  uint32_t ix;
  uint32_t lx;
  uint32_t ib;
  int nm1;
  int sign;
  int i;
  double a;
  double b;
  double temp;
  do
  {
    uint64_t __u = ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i;
    ix = __u >> 32;
    lx = (uint32_t) __u;
  }
  while (0);
  sign = ix >> 31;
  ix &= 0x7fffffff;
  if ((ix | ((lx | (-lx)) >> 31)) > 0x7ff00000)
    return x;
  if (sign && ((ix | lx) != 0))
    return 0 / 0.0;
  if (ix == 0x7ff00000)
    return 0.0;
  if (n == 0)
    return y0(x);
  if (n < 0)
  {
    nm1 = -(n + 1);
    sign = n & 1;
  }
  else
  {
    nm1 = n - 1;
    sign = 0;
  }
  if (nm1 == 0)
    return (sign) ? (-y1(x)) : (y1(x));
  if (ix >= 0x52d00000)
  {
    switch (nm1 & 3)
    {
      case 0:
        temp = (-sin(x)) - cos(x);
        break;

      case 1:
        temp = (-sin(x)) + cos(x);
        break;

      case 2:
        temp = sin(x) + cos(x);
        break;

      default:

      case 3:
        temp = sin(x) - cos(x);
        break;

    }

    b = (invsqrtpi * temp) / sqrt(x);
  }
  else
  {
    a = y0(x);
    b = y1(x);
    do
    {
      ib = ((union 
      {
        double _f;
        uint64_t _i;
      }){b})._i >> 32;
    }
    while (0);
    for (i = 0; (i < nm1) && (ib != 0xfff00000);)
    {
      i++;
      temp = b;
      b = (((2.0 * i) / x) * b) - a;
      do
      {
        ib = ((union 
        {
          double _f;
          uint64_t _i;
        }){b})._i >> 32;
      }
      while (0);
      a = temp;
    }

  }
  return (sign) ? (-b) : (b);
}

