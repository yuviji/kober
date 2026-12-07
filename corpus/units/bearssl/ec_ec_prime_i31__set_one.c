typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
void set_one(uint32_t *x, const uint32_t *p)
{
  size_t plen;
  plen = (p[0] + 63) >> 5;
  memset(x, 0, plen * (sizeof(*x)));
  x[0] = p[0];
  x[1] = 0x00000001;
}

