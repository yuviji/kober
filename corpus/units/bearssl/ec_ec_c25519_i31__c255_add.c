typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i31_add(uint32_t *a, const uint32_t *b, uint32_t ctl);
uint32_t br_i31_sub(uint32_t *a, const uint32_t *b, uint32_t ctl);
static const uint32_t C255_P[] = {0x00000107, 0x7FFFFFED, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x0000007F};
void c255_add(uint32_t *d, const uint32_t *a, const uint32_t *b)
{
  uint32_t ctl;
  uint32_t t[10];
  memcpy(t, a, sizeof(t));
  ctl = br_i31_add(t, b, 1);
  ctl |= NOT(br_i31_sub(t, C255_P, 0));
  br_i31_sub(t, C255_P, ctl);
  memcpy(d, t, sizeof(t));
}

