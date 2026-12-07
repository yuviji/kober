typedef double double_t;
typedef long int64_t;
typedef unsigned long uint64_t;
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
double_t log_inline(uint64_t ix, double_t *tail)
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

