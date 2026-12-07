typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned short uint16_t;
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
static const uint16_t C255_P[] = {0x0110, 0x7FED, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF};
void c255_mul(uint16_t *d, const uint16_t *a, const uint16_t *b)
{
  uint16_t t[18];
  br_i15_montymul(t, a, b, C255_P, 0x4A1B);
  memcpy(d, t, sizeof(t));
}

