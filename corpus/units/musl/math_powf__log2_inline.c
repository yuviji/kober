typedef double double_t;
double y0(double);
typedef int int32_t;
typedef unsigned int uint32_t;
extern const struct powf_log2_data
{
  struct 
  {
    double invc;
    double logc;
  } tab[1 << 4];
  double poly[5];
} __powf_log2_data;
double_t log2_inline(uint32_t ix)
{
  double_t z;
  double_t r;
  double_t r2;
  double_t r4;
  double_t p;
  double_t q;
  double_t y;
  double_t y0;
  double_t invc;
  double_t logc;
  uint32_t iz;
  uint32_t top;
  uint32_t tmp;
  int k;
  int i;
  tmp = ix - 0x3f330000;
  i = (tmp >> (23 - 4)) % (1 << 4);
  top = tmp & 0xff800000;
  iz = ix - top;
  k = ((int32_t) top) >> (23 - 0);
  invc = __powf_log2_data.tab[i].invc;
  logc = __powf_log2_data.tab[i].logc;
  z = (double_t) ((union 
  {
    uint32_t _i;
    float _f;
  }){iz})._f;
  r = (z * invc) - 1;
  y0 = logc + ((double_t) k);
  r2 = r * r;
  y = (__powf_log2_data.poly[0] * r) + __powf_log2_data.poly[1];
  p = (__powf_log2_data.poly[2] * r) + __powf_log2_data.poly[3];
  r4 = r2 * r2;
  q = (__powf_log2_data.poly[4] * r) + y0;
  q = (p * r2) + q;
  y = (y * r4) + q;
  return y;
}

