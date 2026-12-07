typedef double double_t;
double y0(double);
typedef int int32_t;
typedef unsigned int uint32_t;
inline static float eval_as_float(float x)
{
  float y = x;
  return y;
}

float __math_divzerof(uint32_t);
float __math_invalidf(float);
extern const struct logf_data
{
  struct 
  {
    double invc;
    double logc;
  } tab[1 << 4];
  double ln2;
  double poly[4 - 1];
} __logf_data;
float logf(float x)
{
  double_t z;
  double_t r;
  double_t r2;
  double_t y;
  double_t y0;
  double_t invc;
  double_t logc;
  uint32_t ix;
  uint32_t iz;
  uint32_t tmp;
  int k;
  int i;
  ix = ((union 
  {
    float _f;
    uint32_t _i;
  }){x})._i;
  if (1 && __builtin_expect(ix == 0x3f800000, 0))
    return 0;
  if (__builtin_expect((ix - 0x00800000) >= (0x7f800000 - 0x00800000), 0))
  {
    if ((ix * 2) == 0)
      return __math_divzerof(1);
    if (ix == 0x7f800000)
      return x;
    if ((ix & 0x80000000) || ((ix * 2) >= 0xff000000))
      return __math_invalidf(x);
    ix = ((union 
    {
      float _f;
      uint32_t _i;
    }){x * 0x1p23f})._i;
    ix -= 23 << 23;
  }
  tmp = ix - 0x3f330000;
  i = (tmp >> (23 - 4)) % (1 << 4);
  k = ((int32_t) tmp) >> 23;
  iz = ix - (tmp & 0xff800000);
  invc = __logf_data.tab[i].invc;
  logc = __logf_data.tab[i].logc;
  z = (double_t) ((union 
  {
    uint32_t _i;
    float _f;
  }){iz})._f;
  r = (z * invc) - 1;
  y0 = logc + (((double_t) k) * __logf_data.ln2);
  r2 = r * r;
  y = (__logf_data.poly[1] * r) + __logf_data.poly[2];
  y = (__logf_data.poly[0] * r2) + y;
  y = (y * r2) + (y0 + r);
  return eval_as_float(y);
}

