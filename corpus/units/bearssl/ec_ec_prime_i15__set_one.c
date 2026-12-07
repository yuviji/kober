typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned short uint16_t;
void set_one(uint16_t *x, const uint16_t *p)
{
  size_t plen;
  plen = (p[0] + 31) >> 4;
  memset(x, 0, plen * (sizeof(*x)));
  x[0] = p[0];
  x[1] = 0x0001;
}

