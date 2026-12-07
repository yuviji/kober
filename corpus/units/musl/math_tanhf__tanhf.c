typedef unsigned int uint32_t;
float expm1f(float);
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

float tanhf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {.f = x};
  uint32_t w;
  int sign;
  float t;
  sign = u.i >> 31;
  u.i &= 0x7fffffff;
  x = u.f;
  w = u.i;
  if (w > 0x3f0c9f54)
  {
    if (w > 0x41200000)
    {
      t = 1 + (0 / x);
    }
    else
    {
      t = expm1f(2 * x);
      t = 1 - (2 / (t + 2));
    }
  }
  else
    if (w > 0x3e82c578)
  {
    t = expm1f(2 * x);
    t = t / (t + 2);
  }
  else
    if (w >= 0x00800000)
  {
    t = expm1f((-2) * x);
    t = (-t) / (t + 2);
  }
  else
  {
    do
    {
      if ((sizeof(x * x)) == (sizeof(float)))
      {
        fp_force_evalf(x * x);
      }
      else
        if ((sizeof(x * x)) == (sizeof(double)))
      {
        fp_force_eval(x * x);
      }
      else
      {
        fp_force_evall(x * x);
      }
    }
    while (0);
    t = x;
  }
  return (sign) ? (-t) : (t);
}

