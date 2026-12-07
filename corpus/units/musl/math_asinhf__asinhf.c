typedef unsigned int uint32_t;
float logf(float);
float log1pf(float);
float sqrtf(float);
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

float asinhf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {.f = x};
  uint32_t i = u.i & 0x7fffffff;
  unsigned int s = u.i >> 31;
  u.i = i;
  x = u.f;
  if (i >= (0x3f800000 + (12 << 23)))
  {
    x = logf(x) + 0.693147180559945309417232121458176568f;
  }
  else
    if (i >= (0x3f800000 + (1 << 23)))
  {
    x = logf((2 * x) + (1 / (sqrtf((x * x) + 1) + x)));
  }
  else
    if (i >= (0x3f800000 - (12 << 23)))
  {
    x = log1pf(x + ((x * x) / (sqrtf((x * x) + 1) + 1)));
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
  }
  return (s) ? (-x) : (x);
}

