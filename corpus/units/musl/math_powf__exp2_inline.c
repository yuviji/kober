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

extern const struct exp2f_data
{
  uint64_t tab[1 << 5];
  double shift_scaled;
  double poly[3];
  double shift;
  double invln2_scaled;
  double poly_scaled[3];
} __exp2f_data;
float exp2_inline(double_t xd, uint32_t sign_bias)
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

