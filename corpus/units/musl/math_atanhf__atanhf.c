typedef unsigned int uint32_t;
typedef float float_t;
float log1pf(float);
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

float atanhf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {.f = x};
  unsigned int s = u.i >> 31;
  float_t y;
  u.i &= 0x7fffffff;
  y = u.f;
  if (u.i < (0x3f800000 - (1 << 23)))
  {
    if (u.i < (0x3f800000 - (32 << 23)))
    {
      if (u.i < (1 << 23))
        do
      {
        if ((sizeof((float) (y * y))) == (sizeof(float)))
        {
          fp_force_evalf((float) (y * y));
        }
        else
          if ((sizeof((float) (y * y))) == (sizeof(double)))
        {
          fp_force_eval((float) (y * y));
        }
        else
        {
          fp_force_evall((float) (y * y));
        }
      }
      while (0);
    }
    else
    {
      y = 0.5f * log1pf((2 * y) + (((2 * y) * y) / (1 - y)));
    }
  }
  else
  {
    y = 0.5f * log1pf(2 * (y / (1 - y)));
  }
  return (s) ? (-y) : (y);
}

