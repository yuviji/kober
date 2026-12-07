typedef unsigned long uint64_t;
int __fpclassify(double x)
{
  union 
  {
    double f;
    uint64_t i;
  } u = {x};
  int e = (u.i >> 52) & 0x7ff;
  if (!e)
    return (u.i << 1) ? (3) : (2);
  if (e == 0x7ff)
    return (u.i << 12) ? (0) : (1);
  return 4;
}

