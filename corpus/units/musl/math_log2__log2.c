typedef double double_t;
typedef long int64_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static double eval_as_double(double x)
{
  double y = x;
  return y;
}

double __math_divzero(uint32_t);
double __math_invalid(double);
extern const struct log2_data
{
  double invln2hi;
  double invln2lo;
  double poly[7 - 1];
  double poly1[11 - 1];
  struct 
  {
    double invc;
    double logc;
  } tab[1 << 6];
  struct 
  {
    double chi;
    double clo;
  } tab2[1 << 6];
} __log2_data;
inline static uint32_t top16(double x)
{
  return ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i >> 48;
}

double log2(double x)
{
  double_t z;
  double_t r;
  double_t r2;
  double_t r4;
  double_t y;
  double_t invc;
  double_t logc;
  double_t kd;
  double_t hi;
  double_t lo;
  double_t t1;
  double_t t2;
  double_t t3;
  double_t p;
  uint64_t ix;
  uint64_t iz;
  uint64_t tmp;
  uint32_t top;
  int k;
  int i;
  ix = ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i;
  top = top16(x);
  if (__builtin_expect((ix - ((union 
  {
    double _f;
    uint64_t _i;
  }){1.0 - 0x1.5b51p-5})._i) < (((union 
  {
    double _f;
    uint64_t _i;
  }){1.0 + 0x1.6ab2p-5})._i - ((union 
  {
    double _f;
    uint64_t _i;
  }){1.0 - 0x1.5b51p-5})._i), 0))
  {
    if (1 && __builtin_expect(ix == ((union 
    {
      double _f;
      uint64_t _i;
    }){1.0})._i, 0))
      return 0;
    r = x - 1.0;
    double_t rhi;
    double_t rlo;
    rhi = ((union 
    {
      uint64_t _i;
      double _f;
    }){((union 
    {
      double _f;
      uint64_t _i;
    }){r})._i & ((-1ULL) << 32)})._f;
    rlo = r - rhi;
    hi = rhi * __log2_data.invln2hi;
    lo = (rlo * __log2_data.invln2hi) + (r * __log2_data.invln2lo);
    r2 = r * r;
    r4 = r2 * r2;
    p = r2 * (__log2_data.poly1[0] + (r * __log2_data.poly1[1]));
    y = hi + p;
    lo += (hi - y) + p;
    lo += r4 * (((__log2_data.poly1[2] + (r * __log2_data.poly1[3])) + (r2 * (__log2_data.poly1[4] + (r * __log2_data.poly1[5])))) + (r4 * ((__log2_data.poly1[6] + (r * __log2_data.poly1[7])) + (r2 * (__log2_data.poly1[8] + (r * __log2_data.poly1[9]))))));
    y += lo;
    return eval_as_double(y);
  }
  if (__builtin_expect((top - 0x0010) >= (0x7ff0 - 0x0010), 0))
  {
    if ((ix * 2) == 0)
      return __math_divzero(1);
    if (ix == ((union 
    {
      double _f;
      uint64_t _i;
    }){__builtin_inff()})._i)
      return x;
    if ((top & 0x8000) || ((top & 0x7ff0) == 0x7ff0))
      return __math_invalid(x);
    ix = ((union 
    {
      double _f;
      uint64_t _i;
    }){x * 0x1p52})._i;
    ix -= 52ULL << 52;
  }
  tmp = ix - 0x3fe6000000000000;
  i = (tmp >> (52 - 6)) % (1 << 6);
  k = ((int64_t) tmp) >> 52;
  iz = ix - (tmp & (0xfffULL << 52));
  invc = __log2_data.tab[i].invc;
  logc = __log2_data.tab[i].logc;
  z = ((union 
  {
    uint64_t _i;
    double _f;
  }){iz})._f;
  kd = (double_t) k;
  double_t rhi;
  double_t rlo;
  r = ((z - __log2_data.tab2[i].chi) - __log2_data.tab2[i].clo) * invc;
  rhi = ((union 
  {
    uint64_t _i;
    double _f;
  }){((union 
  {
    double _f;
    uint64_t _i;
  }){r})._i & ((-1ULL) << 32)})._f;
  rlo = r - rhi;
  t1 = rhi * __log2_data.invln2hi;
  t2 = (rlo * __log2_data.invln2hi) + (r * __log2_data.invln2lo);
  t3 = kd + logc;
  hi = t3 + t1;
  lo = ((t3 - hi) + t1) + t2;
  r2 = r * r;
  r4 = r2 * r2;
  p = ((__log2_data.poly[0] + (r * __log2_data.poly[1])) + (r2 * (__log2_data.poly[2] + (r * __log2_data.poly[3])))) + (r4 * (__log2_data.poly[4] + (r * __log2_data.poly[5])));
  y = (lo + (r2 * p)) + hi;
  return eval_as_double(y);
}

