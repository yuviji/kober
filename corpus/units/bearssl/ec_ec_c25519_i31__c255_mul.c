typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
void br_i31_montymul(uint32_t *d, const uint32_t *x, const uint32_t *y, const uint32_t *m, uint32_t m0i);
static const uint32_t C255_P[] = {0x00000107, 0x7FFFFFED, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x0000007F};
void c255_mul(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t t[10];
  br_i31_montymul(t, a, b, C255_P, 0x286BCA1B);
  memcpy(d, t, sizeof(t));
}

