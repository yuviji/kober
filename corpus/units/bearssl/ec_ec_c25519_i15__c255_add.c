typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
static const uint16_t C255_P[] = {0x0110, 0x7FED, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF};
void c255_add(uint16_t *d, const uint16_t *a, const uint16_t *b)
{
  uint32_t ctl;
  uint16_t t[18];
  memcpy(t, a, sizeof(t));
  ctl = br_i15_add(t, b, 1);
  ctl |= NOT(br_i15_sub(t, C255_P, 0));
  br_i15_sub(t, C255_P, ctl);
  memcpy(d, t, sizeof(t));
}

