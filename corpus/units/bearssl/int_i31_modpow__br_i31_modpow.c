typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
inline static void br_i31_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
void br_i31_to_monty(uint32_t *x, const uint32_t *m);
void br_i31_modpow(uint32_t *x, const unsigned char *e, size_t elen, const uint32_t *m, uint32_t m0i, uint32_t *t1, uint32_t *t2)
{
  size_t mlen;
  uint32_t k;
  mlen = ((m[0] + 63) >> 5) * (sizeof(m[0]));
  memcpy(t1, x, mlen);
  br_i31_to_monty(t1, m);
  br_i31_zero(x, m[0]);
  x[1] = 1;
  for (k = 0; k < (((uint32_t) elen) << 3); k++)
  {
    uint32_t ctl;
    ctl = (e[(elen - 1) - (k >> 3)] >> (k & 7)) & 1;
    br_i31_montymul(t2, x, t1, m, m0i);
    br_ccopy(ctl, x, t2, mlen);
    br_i31_montymul(t2, t1, t1, m, m0i);
    memcpy(t1, t2, mlen);
  }

}

