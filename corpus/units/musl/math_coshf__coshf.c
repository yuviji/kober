typedef unsigned int uint32_t;
float expf(float);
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

float __expo2f(float, float);
float coshf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {.f = x};
  uint32_t w;
  float t;
  u.i &= 0x7fffffff;
  x = u.f;
  w = u.i;
  if (w < 0x3f317217)
  {
    if (w < (0x3f800000 - (12 << 23)))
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
      return 1;
    }
    t = expm1f(x);
    return 1 + ((t * t) / (2 * (1 + t)));
  }
  if (w < 0x42b17217)
  {
    t = expf(x);
    return 0.5f * (t + (1 / t));
  }
  t = __expo2f(x, 1.0f);
  return t;
}

