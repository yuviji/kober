typedef float float_t;
typedef double double_t;
double y0(double);
typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static float eval_as_float(float x)
{
  float y = x;
  return y;
}

inline static double eval_as_double(double x)
{
  double y = x;
  return y;
}

inline static float fp_barrierf(float x)
{
  volatile float y = x;
  return y;
}

float __math_uflowf(uint32_t);
float __math_oflowf(uint32_t);
float __math_invalidf(float);
extern const struct exp2f_data
{
  uint64_t tab[1 << 5];
  double shift_scaled;
  double poly[3];
  double shift;
  double invln2_scaled;
  double poly_scaled[3];
} __exp2f_data;
extern const struct powf_log2_data
{
  struct 
  {
    double invc;
    double logc;
  } tab[1 << 4];
  double poly[5];
} __powf_log2_data;
inline static double_t log2_inline(uint32_t ix)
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

inline static float exp2_inline(double_t xd, uint32_t sign_bias)
{
  uint64_t ki;
  uint64_t ski;
  uint64_t t;
  double_t kd;
  double_t z;
  double_t r;
  double_t r2;
  double_t y;
  double_t s;
  kd = eval_as_double(xd + __exp2f_data.shift_scaled);
  ki = ((union 
  {
    double _f;
    uint64_t _i;
  }){kd})._i;
  kd -= __exp2f_data.shift_scaled;
  r = xd - kd;
  t = __exp2f_data.tab[ki % (1 << 5)];
  ski = ki + sign_bias;
  t += ski << (52 - 5);
  s = ((union 
  {
    uint64_t _i;
    double _f;
  }){t})._f;
  z = (__exp2f_data.poly[0] * r) + __exp2f_data.poly[1];
  r2 = r * r;
  y = (__exp2f_data.poly[2] * r) + 1;
  y = (z * r2) + y;
  y = y * s;
  return eval_as_float(y);
}

inline static int checkint(uint32_t iy)
{
  int e = (iy >> 23) & 0xff;
  if (e < 0x7f)
    return 0;
  if (e > (0x7f + 23))
    return 2;
  if (iy & ((1 << ((0x7f + 23) - e)) - 1))
    return 0;
  if (iy & (1 << ((0x7f + 23) - e)))
    return 1;
  return 2;
}

inline static int zeroinfnan(uint32_t ix)
{
  return ((2 * ix) - 1) >= ((2u * 0x7f800000) - 1);
}

float powf(float x, float y)
{
  uint32_t sign_bias = 0;
  uint32_t ix;
  uint32_t iy;
  ix = ((union 
  {
    float _f;
    uint32_t _i;
  }){x})._i;
  iy = ((union 
  {
    float _f;
    uint32_t _i;
  }){y})._i;
  if (__builtin_expect(((ix - 0x00800000) >= (0x7f800000 - 0x00800000)) || zeroinfnan(iy), 0))
  {
    if (__builtin_expect(zeroinfnan(iy), 0))
    {
      if ((2 * iy) == 0)
        return (0) ? (x + y) : (1.0f);
      if (ix == 0x3f800000)
        return (0) ? (x + y) : (1.0f);
      if (((2 * ix) > (2u * 0x7f800000)) || ((2 * iy) > (2u * 0x7f800000)))
        return x + y;
      if ((2 * ix) == (2 * 0x3f800000))
        return 1.0f;
      if (((2 * ix) < (2 * 0x3f800000)) == (!(iy & 0x80000000)))
        return 0.0f;
      return y * y;
    }
    if (__builtin_expect(zeroinfnan(ix), 0))
    {
      float_t x2 = x * x;
      if ((ix & 0x80000000) && (checkint(iy) == 1))
        x2 = -x2;
      return (iy & 0x80000000) ? (fp_barrierf(1 / x2)) : (x2);
    }
    if (ix & 0x80000000)
    {
      int yint = checkint(iy);
      if (yint == 0)
        return __math_invalidf(x);
      if (yint == 1)
        sign_bias = 1 << (5 + 11);
      ix &= 0x7fffffff;
    }
    if (ix < 0x00800000)
    {
      ix = ((union 
      {
        float _f;
        uint32_t _i;
      }){x * 0x1p23f})._i;
      ix &= 0x7fffffff;
      ix -= 23 << 23;
    }
  }
  double_t logx = log2_inline(ix);
  double_t ylogx = y * logx;
  if (__builtin_expect(((((union 
  {
    double _f;
    uint64_t _i;
  }){ylogx})._i >> 47) & 0xffff) >= (((union 
  {
    double _f;
    uint64_t _i;
  }){126.0 * ((double) (1 << 0))})._i >> 47), 0))
  {
    if (ylogx > (0x1.fffffffd1d571p+6 * ((double) (1 << 0))))
      return __math_oflowf(sign_bias);
    if (ylogx <= ((-150.0) * ((double) (1 << 0))))
      return __math_uflowf(sign_bias);
  }
  return exp2_inline(ylogx, sign_bias);
}

