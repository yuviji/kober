typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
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

static const long double toint = 1 / 1.0842021724855044340e-19L;
long double roundl(long double x)
{
  union ldshape u = {x};
  int e = u.i.se & 0x7fff;
  long double y;
  if (e >= ((0x3fff + 64) - 1))
    return x;
  if (u.i.se >> 15)
    x = -x;
  if (e < (0x3fff - 1))
  {
    do
    {
      if ((sizeof(x + toint)) == (sizeof(float)))
      {
        fp_force_evalf(x + toint);
      }
      else
        if ((sizeof(x + toint)) == (sizeof(double)))
      {
        fp_force_eval(x + toint);
      }
      else
      {
        fp_force_evall(x + toint);
      }
    }
    while (0);
    return 0 * u.f;
  }
  y = ((x + toint) - toint) - x;
  if (y > 0.5)
    y = (y + x) - 1;
  else
    if (y <= (-0.5))
    y = (y + x) + 1;
  else
    y = y + x;
  if (u.i.se >> 15)
    y = -y;
  return y;
}

