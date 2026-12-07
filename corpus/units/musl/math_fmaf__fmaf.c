int feclearexcept(int);
int feraiseexcept(int);
int fetestexcept(int);
int fegetround(void);
typedef unsigned long uint64_t;
float fmaf(float x, float y, float z)
{
  #pragma STDC FENV_ACCESS ON
  double xy;
  double result;
  union 
  {
    double f;
    uint64_t i;
  } u;
  int e;
  xy = ((double) x) * y;
  result = xy + z;
  u.f = result;
  e = (u.i >> 52) & 0x7ff;
  if (((((u.i & 0x1fffffff) != 0x10000000) || (e == 0x7ff)) || (((result - xy) == z) && ((result - z) == xy))) || (fegetround() != 0))
  {
    if (((e < (0x3ff - 126)) && (e >= (0x3ff - 149))) && fetestexcept(32))
    {
      feclearexcept(32);
      volatile float vz = z;
      result = xy + vz;
      if (fetestexcept(32))
        feraiseexcept(16);
      else
        feraiseexcept(32);
    }
    z = result;
    return z;
  }
  double err;
  int neg = u.i >> 63;
  if (neg == (z > xy))
    err = (xy - result) + z;
  else
    err = (z - result) + xy;
  if (neg == (err < 0))
    u.i++;
  else
    u.i--;
  z = u.f;
  return z;
}

