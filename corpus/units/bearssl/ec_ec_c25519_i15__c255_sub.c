typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
static const uint16_t C255_P[] = {0x0110, 0x7FED, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF};
void c255_sub(uint16_t *d, const uint16_t *a, const uint16_t *b)
{
  uint16_t t[18];
  memcpy(t, a, sizeof(t));
  br_i15_add(t, C255_P, br_i15_sub(t, b, 1));
  memcpy(d, t, sizeof(t));
}

