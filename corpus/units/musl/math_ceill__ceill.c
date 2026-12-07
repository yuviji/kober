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
long double ceill(long double x)
{
  union ldshape u = {x};
  int e = u.i.se & 0x7fff;
  long double y;
  if ((e >= ((0x3fff + 64) - 1)) || (x == 0))
    return x;
  if (u.i.se >> 15)
    y = ((x - toint) + toint) - x;
  else
    y = ((x + toint) - toint) - x;
  if (e <= (0x3fff - 1))
  {
    do
    {
      if ((sizeof(y)) == (sizeof(float)))
      {
        fp_force_evalf(y);
      }
      else
        if ((sizeof(y)) == (sizeof(double)))
      {
        fp_force_eval(y);
      }
      else
      {
        fp_force_evall(y);
      }
    }
    while (0);
    return (u.i.se >> 15) ? (-0.0) : (1);
  }
  if (y < 0)
    return (x + y) + 1;
  return x + y;
}

