typedef double double_t;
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

float __math_uflowf(uint32_t);
float __math_oflowf(uint32_t);
extern const struct exp2f_data
{
  uint64_t tab[1 << 5];
  double shift_scaled;
  double poly[3];
  double shift;
  double invln2_scaled;
  double poly_scaled[3];
} __exp2f_data;
inline static uint32_t top12(float x)
{
  return ((union 
  {
    float _f;
    uint32_t _i;
  }){x})._i >> 20;
}

float expf(float x)
{
  uint32_t abstop;
  uint64_t ki;
  uint64_t t;
  double_t kd;
  double_t xd;
  double_t z;
  double_t r;
  double_t r2;
  double_t y;
  double_t s;
  xd = (double_t) x;
  abstop = top12(x) & 0x7ff;
  if (__builtin_expect(abstop >= top12(88.0f), 0))
  {
    if (((union 
    {
      float _f;
      uint32_t _i;
    }){x})._i == ((union 
    {
      float _f;
      uint32_t _i;
    }){-__builtin_inff()})._i)
      return 0.0f;
    if (abstop >= top12(__builtin_inff()))
      return x + x;
    if (x > 0x1.62e42ep6f)
      return __math_oflowf(0);
    if (x < (-0x1.9fe368p6f))
      return __math_uflowf(0);
  }
  z = __exp2f_data.invln2_scaled * xd;
  kd = eval_as_double(z + __exp2f_data.shift);
  ki = ((union 
  {
    double _f;
    uint64_t _i;
  }){kd})._i;
  kd -= __exp2f_data.shift;
  r = z - kd;
  t = __exp2f_data.tab[ki % (1 << 5)];
  t += ki << (52 - 5);
  s = ((union 
  {
    uint64_t _i;
    double _f;
  }){t})._f;
  z = (__exp2f_data.poly_scaled[0] * r) + __exp2f_data.poly_scaled[1];
  r2 = r * r;
  y = (__exp2f_data.poly_scaled[2] * r) + 1;
  y = (z * r2) + y;
  y = y * s;
  return eval_as_float(y);
}

