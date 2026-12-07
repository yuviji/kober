typedef double double_t;
typedef unsigned int uint32_t;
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

double __math_uflow(uint32_t);
double __math_oflow(uint32_t);
extern const struct exp_data
{
  double invln2N;
  double shift;
  double negln2hiN;
  double negln2loN;
  double poly[4];
  double exp2_shift;
  double exp2_poly[5];
  uint64_t tab[2 * (1 << 7)];
} __exp_data;
inline static double specialcase(double_t tmp, uint64_t sbits, uint64_t ki)
{
  double_t scale;
  double_t y;
  if ((ki & 0x80000000) == 0)
  {
    sbits -= 1ull << 52;
    scale = ((union 
    {
      uint64_t _i;
      double _f;
    }){sbits})._f;
    y = 2 * (scale + (scale * tmp));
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

inline static uint32_t top12(double x)
{
  return ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i >> 52;
}

double exp2(double x)
{
  uint32_t abstop;
  uint64_t ki;
  uint64_t idx;
  uint64_t top;
  uint64_t sbits;
  double_t kd;
  double_t r;
  double_t r2;
  double_t scale;
  double_t tail;
  double_t tmp;
  abstop = top12(x) & 0x7ff;
  if (__builtin_expect((abstop - top12(0x1p-54)) >= (top12(512.0) - top12(0x1p-54)), 0))
  {
    if ((abstop - top12(0x1p-54)) >= 0x80000000)
      return (1) ? (1.0 + x) : (1.0);
    if (abstop >= top12(1024.0))
    {
      if (((union 
      {
        double _f;
        uint64_t _i;
      }){x})._i == ((union 
      {
        double _f;
        uint64_t _i;
      }){-__builtin_inff()})._i)
        return 0.0;
      if (abstop >= top12(__builtin_inff()))
        return 1.0 + x;
      if (!(((union 
      {
        double _f;
        uint64_t _i;
      }){x})._i >> 63))
        return __math_oflow(0);
      else
        if (((union 
      {
        double _f;
        uint64_t _i;
      }){x})._i >= ((union 
      {
        double _f;
        uint64_t _i;
      }){-1075.0})._i)
        return __math_uflow(0);
    }
    if ((2 * ((union 
    {
      double _f;
      uint64_t _i;
    }){x})._i) > (2 * ((union 
    {
      double _f;
      uint64_t _i;
    }){928.0})._i))
      abstop = 0;
  }
  kd = eval_as_double(x + __exp_data.exp2_shift);
  ki = ((union 
  {
    double _f;
    uint64_t _i;
  }){kd})._i;
  kd -= __exp_data.exp2_shift;
  r = x - kd;
  idx = 2 * (ki % (1 << 7));
  top = ki << (52 - 7);
  tail = ((union 
  {
    uint64_t _i;
    double _f;
  }){__exp_data.tab[idx]})._f;
  sbits = __exp_data.tab[idx + 1] + top;
  r2 = r * r;
  tmp = ((tail + (r * __exp_data.exp2_poly[0])) + (r2 * (__exp_data.exp2_poly[1] + (r * __exp_data.exp2_poly[2])))) + ((r2 * r2) * (__exp_data.exp2_poly[3] + (r * __exp_data.exp2_poly[4])));
  if (__builtin_expect(abstop == 0, 0))
    return specialcase(tmp, sbits, ki);
  scale = ((union 
  {
    uint64_t _i;
    double _f;
  }){sbits})._f;
  return eval_as_double(scale + (scale * tmp));
}

