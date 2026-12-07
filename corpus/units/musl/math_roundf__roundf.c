typedef unsigned int uint32_t;
typedef float float_t;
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

static const float_t toint = 1 / 1.1920928955078125e-07F;
float roundf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  int e = (u.i >> 23) & 0xff;
  float_t y;
  if (e >= (0x7f + 23))
    return x;
  if (u.i >> 31)
    x = -x;
  if (e < (0x7f - 1))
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
  if (y > 0.5f)
    y = (y + x) - 1;
  else
    if (y <= (-0.5f))
    y = (y + x) + 1;
  else
    y = y + x;
  if (u.i >> 31)
    y = -y;
  return y;
}

