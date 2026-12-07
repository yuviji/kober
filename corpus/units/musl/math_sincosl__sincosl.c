typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
double cos(double);
double sin(double);
union ldshape
{
  long double f;
  struct 
  {
    uint64_t m;
    uint16_t se;
  } i;
};
inline static void fp_force_evalf(float x)
{
  volatile float y;
  y = x;
}

inline static void fp_force_eval(double x)
{
  volatile double y;
  y = x;
}

inline static void fp_force_evall(long double x)
{
  volatile long double y;
  y = x;
}

int __rem_pio2l(long double, long double *);
long double __sinl(long double, long double, int);
long double __cosl(long double, long double);
void sincosl(long double x, long double *sin, long double *cos)
{
  union ldshape u = {x};
  unsigned int n;
  long double y[2];
  long double s;
  long double c;
  u.i.se &= 0x7fff;
  if (u.i.se == 0x7fff)
  {
    *sin = (*cos = x - x);
    return;
  }
  if (u.f < 0.78539816339744830962)
  {
    if (u.i.se < (0x3fff - 64))
    {
      if (u.i.se == 0)
        do
      {
        if ((sizeof(x * 0x1p-120f)) == (sizeof(float)))
        {
          fp_force_evalf(x * 0x1p-120f);
        }
        else
          if ((sizeof(x * 0x1p-120f)) == (sizeof(double)))
        {
          fp_force_eval(x * 0x1p-120f);
        }
        else
        {
          fp_force_evall(x * 0x1p-120f);
        }
      }
      while (0);
      *sin = x;
      *cos = 1.0 + x;
      return;
    }
    *sin = __sinl(x, 0, 0);
    *cos = __cosl(x, 0);
    return;
  }
  n = __rem_pio2l(x, y);
  s = __sinl(y[0], y[1], 1);
  c = __cosl(y[0], y[1]);
  switch (n & 3)
  {
    case 0:
      *sin = s;
      *cos = c;
      break;

    case 1:
      *sin = c;
      *cos = -s;
      break;

    case 2:
      *sin = -s;
      *cos = -c;
      break;

    case 3:

    default:
      *sin = -c;
      *cos = s;
      break;

  }

}

