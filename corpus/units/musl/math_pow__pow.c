typedef double double_t;
double fabs(double);
typedef long int64_t;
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
double __math_invalid(double);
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
extern const struct pow_log_data
{
  double ln2hi;
  double ln2lo;
  double poly[8 - 1];
  struct 
  {
    double invc;
    double pad;
    double logc;
    double logctail;
  } tab[1 << 7];
} __pow_log_data;
inline static uint32_t top12(double x)
{
  return ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i >> 52;
}

inline static double_t log_inline(uint64_t ix, double_t *tail)
{
  double_t z;
  double_t r;
  double_t y;
  double_t invc;
  double_t logc;
  double_t logctail;
  double_t kd;
  double_t hi;
  double_t t1;
  double_t t2;
  double_t lo;
  double_t lo1;
  double_t lo2;
  double_t p;
  uint64_t iz;
  uint64_t tmp;
  int k;
  int i;
  tmp = ix - 0x3fe6955500000000;
  i = (tmp >> (52 - 7)) % (1 << 7);
  k = ((int64_t) tmp) >> 52;
  iz = ix - (tmp & (0xfffULL << 52));
  z = ((union 
  {
    uint64_t _i;
    double _f;
  }){iz})._f;
  kd = (double_t) k;
  invc = __pow_log_data.tab[i].invc;
  logc = __pow_log_data.tab[i].logc;
  logctail = __pow_log_data.tab[i].logctail;
  double_t zhi = ((union 
  {
    uint64_t _i;
    double _f;
  }){(iz + (1ULL << 31)) & ((-1ULL) << 32)})._f;
  double_t zlo = z - zhi;
  double_t rhi = (zhi * invc) - 1.0;
  double_t rlo = zlo * invc;
  r = rhi + rlo;
  t1 = (kd * __pow_log_data.ln2hi) + logc;
  t2 = t1 + r;
  lo1 = (kd * __pow_log_data.ln2lo) + logctail;
  lo2 = (t1 - t2) + r;
  double_t ar;
  double_t ar2;
  double_t ar3;
  double_t lo3;
  double_t lo4;
  ar = __pow_log_data.poly[0] * r;
  ar2 = r * ar;
  ar3 = r * ar2;
  double_t arhi = __pow_log_data.poly[0] * rhi;
  double_t arhi2 = rhi * arhi;
  hi = t2 + arhi2;
  lo3 = rlo * (ar + arhi);
  lo4 = (t2 - hi) + arhi2;
  p = ar3 * ((__pow_log_data.poly[1] + (r * __pow_log_data.poly[2])) + (ar2 * ((__pow_log_data.poly[3] + (r * __pow_log_data.poly[4])) + (ar2 * (__pow_log_data.poly[5] + (r * __pow_log_data.poly[6]))))));
  lo = (((lo1 + lo2) + lo3) + lo4) + p;
  y = hi + lo;
  *tail = (hi - y) + lo;
  return y;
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

inline static double exp_inline(double_t x, double_t xtail, uint32_t sign_bias)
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

inline static int checkint(uint64_t iy)
{
  int e = (iy >> 52) & 0x7ff;
  if (e < 0x3ff)
    return 0;
  if (e > (0x3ff + 52))
    return 2;
  if (iy & ((1ULL << ((0x3ff + 52) - e)) - 1))
    return 0;
  if (iy & (1ULL << ((0x3ff + 52) - e)))
    return 1;
  return 2;
}

inline static int zeroinfnan(uint64_t i)
{
  return ((2 * i) - 1) >= ((2 * ((union 
  {
    double _f;
    uint64_t _i;
  }){__builtin_inff()})._i) - 1);
}

double pow(double x, double y)
{
  uint32_t sign_bias = 0;
  uint64_t ix;
  uint64_t iy;
  uint32_t topx;
  uint32_t topy;
  ix = ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i;
  iy = ((union 
  {
    double _f;
    uint64_t _i;
  }){y})._i;
  topx = top12(x);
  topy = top12(y);
  if (__builtin_expect(((topx - 0x001) >= (0x7ff - 0x001)) || (((topy & 0x7ff) - 0x3be) >= (0x43e - 0x3be)), 0))
  {
    if (__builtin_expect(zeroinfnan(iy), 0))
    {
      if ((2 * iy) == 0)
        return (0) ? (x + y) : (1.0);
      if (ix == ((union 
      {
        double _f;
        uint64_t _i;
      }){1.0})._i)
        return (0) ? (x + y) : (1.0);
      if (((2 * ix) > (2 * ((union 
      {
        double _f;
        uint64_t _i;
      }){__builtin_inff()})._i)) || ((2 * iy) > (2 * ((union 
      {
        double _f;
        uint64_t _i;
      }){__builtin_inff()})._i)))
        return x + y;
      if ((2 * ix) == (2 * ((union 
      {
        double _f;
        uint64_t _i;
      }){1.0})._i))
        return 1.0;
      if (((2 * ix) < (2 * ((union 
      {
        double _f;
        uint64_t _i;
      }){1.0})._i)) == (!(iy >> 63)))
        return 0.0;
      return y * y;
    }
    if (__builtin_expect(zeroinfnan(ix), 0))
    {
      double_t x2 = x * x;
      if ((ix >> 63) && (checkint(iy) == 1))
        x2 = -x2;
      return (iy >> 63) ? (fp_barrier(1 / x2)) : (x2);
    }
    if (ix >> 63)
    {
      int yint = checkint(iy);
      if (yint == 0)
        return __math_invalid(x);
      if (yint == 1)
        sign_bias = 0x800 << 7;
      ix &= 0x7fffffffffffffff;
      topx &= 0x7ff;
    }
    if (((topy & 0x7ff) - 0x3be) >= (0x43e - 0x3be))
    {
      if (ix == ((union 
      {
        double _f;
        uint64_t _i;
      }){1.0})._i)
        return 1.0;
      if ((topy & 0x7ff) < 0x3be)
      {
        if (1)
          return (ix > ((union 
        {
          double _f;
          uint64_t _i;
        }){1.0})._i) ? (1.0 + y) : (1.0 - y);
        else
          return 1.0;
      }
      return ((ix > ((union 
      {
        double _f;
        uint64_t _i;
      }){1.0})._i) == (topy < 0x800)) ? (__math_oflow(0)) : (__math_uflow(0));
    }
    if (topx == 0)
    {
      ix = ((union 
      {
        double _f;
        uint64_t _i;
      }){x * 0x1p52})._i;
      ix &= 0x7fffffffffffffff;
      ix -= 52ULL << 52;
    }
  }
  double_t lo;
  double_t hi = log_inline(ix, &lo);
  double_t ehi;
  double_t elo;
  double_t yhi = ((union 
  {
    uint64_t _i;
    double _f;
  }){iy & ((-1ULL) << 27)})._f;
  double_t ylo = y - yhi;
  double_t lhi = ((union 
  {
    uint64_t _i;
    double _f;
  }){((union 
  {
    double _f;
    uint64_t _i;
  }){hi})._i & ((-1ULL) << 27)})._f;
  double_t llo = (hi - lhi) + lo;
  ehi = yhi * lhi;
  elo = (ylo * lhi) + (y * llo);
  return exp_inline(ehi, elo, sign_bias);
}

