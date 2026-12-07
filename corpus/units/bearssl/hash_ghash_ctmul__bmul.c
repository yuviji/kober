typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void bmul(uint32_t *hi, uint32_t *lo, uint32_t x, uint32_t y)
{
  uint32_t x0;
  uint32_t x1;
  uint32_t x2;
  uint32_t x3;
  uint32_t y0;
  uint32_t y1;
  uint32_t y2;
  uint32_t y3;
  uint64_t z0;
  uint64_t z1;
  uint64_t z2;
  uint64_t z3;
  uint64_t z;
  x0 = x & ((uint32_t) 0x11111111);
  x1 = x & ((uint32_t) 0x22222222);
  x2 = x & ((uint32_t) 0x44444444);
  x3 = x & ((uint32_t) 0x88888888);
  y0 = y & ((uint32_t) 0x11111111);
  y1 = y & ((uint32_t) 0x22222222);
  y2 = y & ((uint32_t) 0x44444444);
  y3 = y & ((uint32_t) 0x88888888);
  z0 = (((((uint64_t) x0) * ((uint64_t) y0)) ^ (((uint64_t) x1) * ((uint64_t) y3))) ^ (((uint64_t) x2) * ((uint64_t) y2))) ^ (((uint64_t) x3) * ((uint64_t) y1));
  z1 = (((((uint64_t) x0) * ((uint64_t) y1)) ^ (((uint64_t) x1) * ((uint64_t) y0))) ^ (((uint64_t) x2) * ((uint64_t) y3))) ^ (((uint64_t) x3) * ((uint64_t) y2));
  z2 = (((((uint64_t) x0) * ((uint64_t) y2)) ^ (((uint64_t) x1) * ((uint64_t) y1))) ^ (((uint64_t) x2) * ((uint64_t) y0))) ^ (((uint64_t) x3) * ((uint64_t) y3));
  z3 = (((((uint64_t) x0) * ((uint64_t) y3)) ^ (((uint64_t) x1) * ((uint64_t) y2))) ^ (((uint64_t) x2) * ((uint64_t) y1))) ^ (((uint64_t) x3) * ((uint64_t) y0));
  z0 &= (uint64_t) 0x1111111111111111;
  z1 &= (uint64_t) 0x2222222222222222;
  z2 &= (uint64_t) 0x4444444444444444;
  z3 &= (uint64_t) 0x8888888888888888;
  z = ((z0 | z1) | z2) | z3;
  *lo = (uint32_t) z;
  *hi = (uint32_t) (z >> 32);
}

