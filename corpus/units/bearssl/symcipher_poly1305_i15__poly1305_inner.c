typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

uint32_t br_i15_add(uint16_t *a, const uint16_t *b, uint32_t ctl);
uint32_t br_i15_sub(uint16_t *a, const uint16_t *b, uint32_t ctl);
void br_i15_montymul(uint16_t *d, const uint16_t *x, const uint16_t *y, const uint16_t *m, uint16_t m0i);
uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m);
static const uint16_t P1305[] = {0x008A, 0x7FFB, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x03FF};
void poly1305_inner(uint16_t *a, const uint16_t *r, const void *data, size_t len)
{
  const unsigned char *buf;
  buf = data;
  while (len > 0)
  {
    unsigned char tmp[16];
    unsigned char rev[16];
    uint16_t b[10];
    uint32_t ctl;
    int i;
    if (len < 16)
    {
      memset(tmp, 0, sizeof(tmp));
      memcpy(tmp, buf, len);
      buf = tmp;
      len = 16;
    }
    for (i = 0; i < 16; i++)
    {
      rev[i] = buf[15 - i];
    }

    br_i15_decode_mod(b, rev, sizeof(rev), P1305);
    b[9] |= 0x0100;
    ctl = br_i15_add(b, a, 1);
    ctl |= NOT(br_i15_sub(b, P1305, 0));
    br_i15_sub(b, P1305, ctl);
    br_i15_montymul(a, b, r, P1305, 0x4CCD);
    buf += 16;
    len -= 16;
  }

}

