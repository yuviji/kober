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

float truncf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  int e = (((int) ((u.i >> 23) & 0xff)) - 0x7f) + 9;
  uint32_t m;
  if (e >= (23 + 9))
    return x;
  if (e < 9)
    e = 1;
  m = (-1U) >> e;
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
  u.i &= ~m;
  return u.f;
}

