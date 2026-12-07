typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
inline static float eval_as_float(float x)
{
  float y = x;
  return y;
}

float __math_invalidf(float);
extern const uint16_t __rsqrt_tab[128];
inline static uint32_t mul32(uint32_t a, uint32_t b)
{
  return (((uint64_t) a) * b) >> 32;
}

float sqrtf(float x)
{
  uint32_t ix;
  uint32_t m;
  uint32_t m1;
  uint32_t m0;
  uint32_t even;
  uint32_t ey;
  ix = ((union 
  {
    float _f;
    uint32_t _i;
  }){x})._i;
  if (__builtin_expect((ix - 0x00800000) >= (0x7f800000 - 0x00800000), 0))
  {
    if ((ix * 2) == 0)
      return x;
    if (ix == 0x7f800000)
      return x;
    if (ix > 0x7f800000)
      return __math_invalidf(x);
    ix = ((union 
    {
      float _f;
      uint32_t _i;
    }){x * 0x1p23f})._i;
    ix -= 23 << 23;
  }
  even = ix & 0x00800000;
  m1 = (ix << 8) | 0x80000000;
  m0 = (ix << 7) & 0x7fffffff;
  m = (even) ? (m0) : (m1);
  ey = ix >> 1;
  ey += 0x3f800000 >> 1;
  ey &= 0x7f800000;
  static const uint32_t three = 0xc0000000;
  uint32_t r;
  uint32_t s;
  uint32_t d;
  uint32_t u;
  uint32_t i;
  i = (ix >> 17) % 128;
  r = ((uint32_t) __rsqrt_tab[i]) << 16;
  s = mul32(m, r);
  d = mul32(s, r);
  u = three - d;
  r = mul32(r, u) << 1;
  s = mul32(s, u) << 1;
  d = mul32(s, r);
  u = three - d;
  s = mul32(s, u);
  s = (s - 1) >> 6;
  uint32_t d0;
  uint32_t d1;
  uint32_t d2;
  float y;
  float t;
  d0 = (m << 16) - (s * s);
  d1 = s - d0;
  d2 = (d1 + s) + 1;
  s += d1 >> 31;
  s &= 0x007fffff;
  s |= ey;
  y = ((union 
  {
    uint32_t _i;
    float _f;
  }){s})._f;
  if (1)
  {
    uint32_t tiny = (__builtin_expect(d2 == 0, 0)) ? (0) : (0x01000000);
    tiny |= (d1 ^ d2) & 0x80000000;
    t = ((union 
    {
      uint32_t _i;
      float _f;
    }){tiny})._f;
    y = eval_as_float(y + t);
  }
  return y;
}

