typedef unsigned int uint32_t;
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

float ceilf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  int e = ((int) ((u.i >> 23) & 0xff)) - 0x7f;
  uint32_t m;
  if (e >= 23)
    return x;
  if (e >= 0)
  {
    m = 0x007fffff >> e;
    if ((u.i & m) == 0)
      return x;
    do
    {
      if ((sizeof(x + 0x1p120f)) == (sizeof(float)))
      {
        fp_force_evalf(x + 0x1p120f);
      }
      else
        if ((sizeof(x + 0x1p120f)) == (sizeof(double)))
      {
        fp_force_eval(x + 0x1p120f);
      }
      else
      {
        fp_force_evall(x + 0x1p120f);
      }
    }
    while (0);
    if ((u.i >> 31) == 0)
      u.i += m;
    u.i &= ~m;
  }
  else
  {
    do
    {
      if ((sizeof(x + 0x1p120f)) == (sizeof(float)))
      {
        fp_force_evalf(x + 0x1p120f);
      }
      else
        if ((sizeof(x + 0x1p120f)) == (sizeof(double)))
      {
        fp_force_eval(x + 0x1p120f);
      }
      else
      {
        fp_force_evall(x + 0x1p120f);
      }
    }
    while (0);
    if (u.i >> 31)
      u.f = -0.0;
    else
      if (u.i << 1)
      u.f = 1.0;
  }
  return u.f;
}

