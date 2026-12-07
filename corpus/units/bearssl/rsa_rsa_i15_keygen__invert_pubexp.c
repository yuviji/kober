typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

uint16_t br_i15_ninv15(uint16_t x);
uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_moddiv(uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i, uint16_t *t);
uint32_t invert_pubexp(uint16_t *d, const uint16_t *m, uint32_t e, uint16_t *t)
{
  uint16_t *f;
  uint32_t r;
  f = t;
  t += 1 + ((m[0] + 15) >> 4);
  br_i15_zero(d, m[0]);
  d[1] = 1;
  br_i15_zero(f, m[0]);
  f[1] = e & 0x7FFF;
  f[2] = (e >> 15) & 0x7FFF;
  f[3] = e >> 30;
  r = br_i15_moddiv(d, f, m, br_i15_ninv15(m[1]), t);
  br_i15_add(d, m, (uint32_t) (1 - (d[1] & 1)));
  return r;
}

