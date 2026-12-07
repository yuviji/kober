typedef unsigned int uint32_t;
int __fpclassifyf(float x)
{
  union 
  {
    float f;
    uint32_t i;
  } u = {x};
  int e = (u.i >> 23) & 0xff;
  if (!e)
    return (u.i << 1) ? (3) : (2);
  if (e == 0xff)
    return (u.i << 9) ? (0) : (1);
  return 4;
}

