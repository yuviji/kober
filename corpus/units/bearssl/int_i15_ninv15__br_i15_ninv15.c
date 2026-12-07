typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
}

uint16_t br_i15_ninv15(uint16_t x)
{
  uint32_t y;
  y = 2 - x;
  y = ((uint32_t) y) * ((uint32_t) (2 - (((uint32_t) x) * ((uint32_t) y))));
  y = ((uint32_t) y) * ((uint32_t) (2 - (((uint32_t) x) * ((uint32_t) y))));
  y = ((uint32_t) y) * ((uint32_t) (2 - (((uint32_t) x) * ((uint32_t) y))));
  return MUX(x & 1, -y, 0) & 0x7FFF;
}

