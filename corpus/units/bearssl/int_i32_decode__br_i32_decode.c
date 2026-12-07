typedef unsigned long size_t;
typedef unsigned int uint32_t;
inline static unsigned int br_dec16be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((unsigned int) buf[0]) << 8) | ((unsigned int) buf[1]);
}

inline static uint32_t br_dec32be(const void *src)
{
  const unsigned char *buf;
  buf = src;
  return (((((uint32_t) buf[0]) << 24) | (((uint32_t) buf[1]) << 16)) | (((uint32_t) buf[2]) << 8)) | ((uint32_t) buf[3]);
}

uint32_t br_i32_bit_length(uint32_t *x, size_t xlen);
void br_i32_decode(uint32_t *x, const void *src, size_t len)
{
  const unsigned char *buf;
  size_t u;
  size_t v;
  buf = src;
  u = len;
  v = 1;
  for (;;)
  {
    if (u < 4)
    {
      uint32_t w;
      if (u < 2)
      {
        if (u == 0)
        {
          break;
        }
        else
        {
          w = buf[0];
        }
      }
      else
      {
        if (u == 2)
        {
          w = br_dec16be(buf);
        }
        else
        {
          w = (((uint32_t) buf[0]) << 16) | br_dec16be(buf + 1);
        }
      }
      x[v++] = w;
      break;
    }
    else
    {
      u -= 4;
      x[v++] = br_dec32be(buf + u);
    }
  }

  x[0] = br_i32_bit_length(x + 1, v - 1);
}

