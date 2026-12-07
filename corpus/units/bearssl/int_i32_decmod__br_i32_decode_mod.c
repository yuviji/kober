typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef int int32_t;
typedef unsigned int uint32_t;
inline static uint32_t NOT(uint32_t ctl)
{
  return ctl ^ 1;
}

inline static uint32_t MUX(uint32_t ctl, uint32_t x, uint32_t y)
{
  return y ^ ((-ctl) & (x ^ y));
}

inline static uint32_t EQ(uint32_t x, uint32_t y)
{
  uint32_t q;
  q = x ^ y;
  return NOT((q | (-q)) >> 31);
}

inline static uint32_t GT(uint32_t x, uint32_t y)
{
  uint32_t z;
  z = y - x;
  return (z ^ ((x ^ y) & (x ^ z))) >> 31;
}

inline static int32_t CMP(uint32_t x, uint32_t y)
{
  return ((int32_t) GT(x, y)) | (-((int32_t) GT(y, x)));
}

inline static void br_i32_zero(uint32_t *x, uint32_t bit_len)
{
  *(x++) = bit_len;
  memset(x, 0, ((bit_len + 31) >> 5) * (sizeof(*x)));
}

uint32_t br_i32_decode_mod(uint32_t *x, const void *src, size_t len, const uint32_t *m)
{
  const unsigned char *buf;
  uint32_t r;
  size_t u;
  size_t v;
  size_t mlen;
  buf = src;
  mlen = (m[0] + 7) >> 3;
  r = 0;
  for (u = (mlen > len) ? (mlen) : (len); u > 0; u--)
  {
    uint32_t mb;
    uint32_t xb;
    v = u - 1;
    if (v >= mlen)
    {
      mb = 0;
    }
    else
    {
      mb = (m[1 + (v >> 2)] >> ((v & 3) << 3)) & 0xFF;
    }
    if (v >= len)
    {
      xb = 0;
    }
    else
    {
      xb = buf[len - u];
    }
    r = MUX(EQ(r, 0), (uint32_t) CMP(xb, mb), r);
  }

  r >>= 24;
  br_i32_zero(x, m[0]);
  u = (mlen > len) ? (len) : (mlen);
  while (u > 0)
  {
    uint32_t xb;
    xb = buf[len - u] & r;
    u--;
    x[1 + (u >> 2)] |= xb << ((u & 3) << 3);
  }

  return r >> 7;
}

