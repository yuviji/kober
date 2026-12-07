typedef unsigned long size_t;
typedef unsigned int uint32_t;
inline static void br_enc32be(void *dst, uint32_t x)
{
  unsigned char *buf;
  buf = dst;
  buf[0] = (unsigned char) (x >> 24);
  buf[1] = (unsigned char) (x >> 16);
  buf[2] = (unsigned char) (x >> 8);
  buf[3] = (unsigned char) x;
}

void br_i32_encode(void *dst, size_t len, const uint32_t *x)
{
  unsigned char *buf;
  size_t k;
  buf = dst;
  k = (x[0] + 7) >> 3;
  while (len > k)
  {
    *(buf++) = 0;
    len--;
  }

  k = (len + 3) >> 2;
  switch (len & 3)
  {
    case 3:
      *(buf++) = x[k] >> 16;

    case 2:
      *(buf++) = x[k] >> 8;

    case 1:
      *(buf++) = x[k];
      k--;

  }

  while (k > 0)
  {
    br_enc32be(buf, x[k]);
    k--;
    buf += 4;
  }

}

