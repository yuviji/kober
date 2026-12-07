typedef double double_t;
double fabs(double);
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
inline static uint32_t top12(double x)
{
  return ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i >> 52;
}

inline static double specialcase(double_t tmp, uint64_t sbits, uint64_t ki)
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
  if (fabs(y) < 1.0)
  {
    double_t hi;
    double_t lo;
    double_t one = 1.0;
    if (y < 0.0)
      one = -1.0;
    lo = (scale - y) + (scale * tmp);
    hi = one + y;
    lo = ((one - hi) + y) + lo;
    y = eval_as_double(hi + lo) - one;
    if (y == 0.0)
      y = ((union 
    {
      uint64_t _i;
      double _f;
    }){sbits & 0x8000000000000000})._f;
    fp_force_eval(fp_barrier(0x1p-1022) * 0x1p-1022);
  }
  y = 0x1p-1022 * y;
  return eval_as_double(y);
}

double exp_inline(double_t x, double_t xtail, uint32_t sign_bias)
{
  uint32_t abstop;
  uint64_t ki;
  uint64_t idx;
  uint64_t top;
  uint64_t sbits;
  double_t kd;
  double_t z;
  double_t r;
  double_t r2;
  double_t scale;
  double_t tail;
  double_t tmp;
  abstop = top12(x) & 0x7ff;
  if (__builtin_expect((abstop - top12(0x1p-54)) >= (top12(512.0) - top12(0x1p-54)), 0))
  {
    if ((abstop - top12(0x1p-54)) >= 0x80000000)
    {
      double_t one = (1) ? (1.0 + x) : (1.0);
      return (sign_bias) ? (-one) : (one);
    }
    if (abstop >= top12(1024.0))
    {
      if (((union 
      {
        double _f;
        uint64_t _i;
      }){x})._i >> 63)
        return __math_uflow(sign_bias);
      else
        return __math_oflow(sign_bias);
    }
    abstop = 0;
  }
  z = __exp_data.invln2N * x;
  kd = eval_as_double(z + __exp_data.shift);
  ki = ((union 
  {
    double _f;
    uint64_t _i;
  }){kd})._i;
  kd -= __exp_data.shift;
  r = (x + (kd * __exp_data.negln2hiN)) + (kd * __exp_data.negln2loN);
  r += xtail;
  idx = 2 * (ki % (1 << 7));
  top = (ki + sign_bias) << (52 - 7);
  tail = ((union 
  {
    uint64_t _i;
    double _f;
  }){__exp_data.tab[idx]})._f;
  sbits = __exp_data.tab[idx + 1] + top;
  r2 = r * r;
  tmp = ((tail + r) + (r2 * (__exp_data.poly[5 - 5] + (r * __exp_data.poly[6 - 5])))) + ((r2 * r2) * (__exp_data.poly[7 - 5] + (r * __exp_data.poly[8 - 5])));
  if (__builtin_expect(abstop == 0, 0))
    return specialcase(tmp, sbits, ki);
  scale = ((union 
  {
    uint64_t _i;
    double _f;
  }){sbits})._f;
  return eval_as_double(scale + (scale * tmp));
}

