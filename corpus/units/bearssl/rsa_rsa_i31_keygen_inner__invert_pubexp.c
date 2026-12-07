typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
uint32_t br_i31_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

uint32_t br_i31_ninv31(uint32_t x);
uint32_t br_i31_moddiv(uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i, uint32_t *t);
uint32_t invert_pubexp(uint32_t *d, const uint32_t *m, uint32_t e, uint32_t *t)
{
  uint32_t *f;
  uint32_t r;
  f = t;
  t += 1 + ((m[0] + 31) >> 5);
  br_i31_zero(d, m[0]);
  d[1] = 1;
  br_i31_zero(f, m[0]);
  f[1] = e & 0x7FFFFFFF;
  f[2] = e >> 31;
  r = br_i31_moddiv(d, f, m, br_i31_ninv31(m[1]), t);
  br_i31_add(d, m, (uint32_t) (1 - (d[1] & 1)));
  return r;
}

