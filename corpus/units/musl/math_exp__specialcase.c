typedef double double_t;
typedef unsigned long uint64_t;
inline static double eval_as_double(double x)
{
  double y = x;
  return y;
}

inline static double fp_barrier(double x)
{
  volatile double y = x;
  return y;
}

inline static void fp_force_eval(double x)
{
  volatile double y;
  y = x;
}

double specialcase(double_t tmp, uint64_t sbits, uint64_t ki)
{
  double_t scale;
  double_t y;
  if ((ki & 0x80000000) == 0)
  {
    sbits -= 1009ull << 52;
    scale = ((union 
    {
      uint64_t _i;
      double _f;
    }){sbits})._f;
    y = 0x1p1009 * (scale + (scale * tmp));
    return eval_as_double(y);
  }
  sbits += 1022ull << 52;
  scale = ((union 
  {
    uint64_t _i;
    double _f;
  }){sbits})._f;
  y = scale + (scale * tmp);
  if (y < 1.0)
  {
    double_t hi;
    double_t lo;
    lo = (scale - y) + (scale * tmp);
    hi = 1.0 + y;
    lo = ((1.0 - hi) + y) + lo;
    y = eval_as_double(hi + lo) - 1.0;
    if (1 && (y == 0.0))
      y = 0.0;
    fp_force_eval(fp_barrier(0x1p-1022) * 0x1p-1022);
  }
  y = 0x1p-1022 * y;
  return eval_as_double(y);
}

