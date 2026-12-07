typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
}

void cond_rotate(uint32_t ctl, unsigned char *buf, size_t len, size_t num)
{
  unsigned char tmp[64];
  size_t u;
  size_t v;
  for (u = 0, v = num; u < len; u++)
  {
    tmp[u] = MUX(ctl, buf[v], buf[u]);
    if ((++v) == len)
    {
      v = 0;
    }
  }

  memcpy(buf, tmp, len);
}

