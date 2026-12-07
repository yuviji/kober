typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void br_aes_ct64_interleave_in(uint64_t *q0, uint64_t *q1, const uint32_t *w)
{
  uint64_t x0;
  uint64_t x1;
  uint64_t x2;
  uint64_t x3;
  x0 = w[0];
  x1 = w[1];
  x2 = w[2];
  x3 = w[3];
  x0 |= x0 << 16;
  x1 |= x1 << 16;
  x2 |= x2 << 16;
  x3 |= x3 << 16;
  x0 &= (uint64_t) 0x0000FFFF0000FFFF;
  x1 &= (uint64_t) 0x0000FFFF0000FFFF;
  x2 &= (uint64_t) 0x0000FFFF0000FFFF;
  x3 &= (uint64_t) 0x0000FFFF0000FFFF;
  x0 |= x0 << 8;
  x1 |= x1 << 8;
  x2 |= x2 << 8;
  x3 |= x3 << 8;
  x0 &= (uint64_t) 0x00FF00FF00FF00FF;
  x1 &= (uint64_t) 0x00FF00FF00FF00FF;
  x2 &= (uint64_t) 0x00FF00FF00FF00FF;
  x3 &= (uint64_t) 0x00FF00FF00FF00FF;
  *q0 = x0 | (x2 << 8);
  *q1 = x1 | (x3 << 8);
}

