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
extern const struct log_data
{
  double ln2hi;
  double ln2lo;
  double poly[6 - 1];
  double poly1[12 - 1];
  struct 
  {
    double invc;
    double logc;
  } tab[1 << 7];
  struct 
  {
    double chi;
    double clo;
  } tab2[1 << 7];
} __log_data;
inline static uint32_t top16(double x)
{
  return ((union 
  {
    double _f;
    uint64_t _i;
  }){x})._i >> 48;
}

double log(double x)
{
  double_t w;
  double_t z;
  double_t r;
  double_t r2;
  double_t r3;
  double_t y;
  double_t invc;
  double_t logc;
  double_t kd;
  double_t hi;
  double_t lo;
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
  }){1.0 - 0x1p-4})._i) < (((union 
  {
    double _f;
    uint64_t _i;
  }){1.0 + 0x1.09p-4})._i - ((union 
  {
    double _f;
    uint64_t _i;
  }){1.0 - 0x1p-4})._i), 0))
  {
    if (1 && __builtin_expect(ix == ((union 
    {
      double _f;
      uint64_t _i;
    }){1.0})._i, 0))
      return 0;
    r = x - 1.0;
    r2 = r * r;
    r3 = r * r2;
    y = r3 * (((__log_data.poly1[1] + (r * __log_data.poly1[2])) + (r2 * __log_data.poly1[3])) + (r3 * (((__log_data.poly1[4] + (r * __log_data.poly1[5])) + (r2 * __log_data.poly1[6])) + (r3 * (((__log_data.poly1[7] + (r * __log_data.poly1[8])) + (r2 * __log_data.poly1[9])) + (r3 * __log_data.poly1[10]))))));
    w = r * 0x1p27;
    double_t rhi = (r + w) - w;
    double_t rlo = r - rhi;
    w = (rhi * rhi) * __log_data.poly1[0];
    hi = r + w;
    lo = (r - hi) + w;
    lo += (__log_data.poly1[0] * rlo) * (rhi + r);
    y += lo;
    y += hi;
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
  i = (tmp >> (52 - 7)) % (1 << 7);
  k = ((int64_t) tmp) >> 52;
  iz = ix - (tmp & (0xfffULL << 52));
  invc = __log_data.tab[i].invc;
  logc = __log_data.tab[i].logc;
  z = ((union 
  {
    uint64_t _i;
    double _f;
  }){iz})._f;
  r = ((z - __log_data.tab2[i].chi) - __log_data.tab2[i].clo) * invc;
  kd = (double_t) k;
  w = (kd * __log_data.ln2hi) + logc;
  hi = w + r;
  lo = ((w - hi) + r) + (kd * __log_data.ln2lo);
  r2 = r * r;
  y = ((lo + (r2 * __log_data.poly[0])) + ((r * r2) * ((__log_data.poly[1] + (r * __log_data.poly[2])) + (r2 * (__log_data.poly[3] + (r * __log_data.poly[4])))))) + hi;
  return eval_as_double(y);
}

