typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
void br_ccopy(uint32_t ctl, void *dst, const void *src, size_t len);
inline static void br_i15_zero(uint16_t *x, uint16_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 15) >> 4) * (sizeof(*x)));
}

void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
void br_i15_to_monty(uint16_t *x, const uint16_t *m);
void br_i15_modpow(uint16_t *x, const unsigned char *e, size_t elen, const uint16_t *m, uint16_t m0i, uint16_t *t1, uint16_t *t2)
{
  size_t mlen;
  unsigned int k;
  mlen = ((m[0] + 31) >> 4) * (sizeof(m[0]));
  memcpy(t1, x, mlen);
  br_i15_to_monty(t1, m);
  br_i15_zero(x, m[0]);
  x[1] = 1;
  for (k = 0; k < (((unsigned int) elen) << 3); k++)
  {
    uint32_t ctl;
    ctl = (e[(elen - 1) - (k >> 3)] >> (k & 7)) & 1;
    br_i15_montymul(t2, x, t1, m, m0i);
    br_ccopy(ctl, x, t2, mlen);
    br_i15_montymul(t2, t1, t1, m, m0i);
    memcpy(t1, t2, mlen);
  }

}

