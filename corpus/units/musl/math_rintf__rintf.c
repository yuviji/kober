typedef float float_t;
typedef unsigned int uint32_t;
static const float_t toint = 1 / 1.1920928955078125e-07F;
float rintf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  int e = (u.i >> 23) & 0xff;
  int s = u.i >> 31;
  float_t y;
  if (e >= (0x7f + 23))
    return x;
  if (s)
    y = (x - toint) + toint;
  else
    y = (x + toint) - toint;
  if (y == 0)
    return (s) ? (-0.0f) : (0.0f);
  return y;
}

