typedef unsigned long size_t;
typedef unsigned short uint16_t;
inline static void br_enc16be(void *dst, unsigned int x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 8);
  buf[1] = (unsigned char) x;
}

void br_range_enc16be(void *dst, const uint16_t *v, size_t num)
{
  unsigned char *buf;
  buf = dst;
  while ((num--) > 0)
  {
    br_enc16be(buf, *(v++));
    buf += 2;
  }

}

