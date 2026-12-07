typedef unsigned long size_t;
typedef int int32_t;
typedef unsigned short uint16_t;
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

uint32_t br_i15_decode_mod(uint16_t *x, const void *src, size_t len, const uint16_t *m)
{
  const unsigned char *buf;
  size_t mlen;
  size_t tlen;
  int pass;
  uint32_t r;
  buf = src;
  mlen = (m[0] + 15) >> 4;
  tlen = mlen << 1;
  if (tlen < len)
  {
    tlen = len;
  }
  tlen += 4;
  r = 0;
  for (pass = 0; pass < 2; pass++)
  {
    size_t u;
    size_t v;
    uint32_t acc;
    int acc_len;
    v = 1;
    acc = 0;
    acc_len = 0;
    for (u = 0; u < tlen; u++)
    {
      uint32_t b;
      if (u < len)
      {
        b = buf[(len - 1) - u];
      }
      else
      {
        b = 0;
      }
      acc |= b << acc_len;
      acc_len += 8;
      if (acc_len >= 15)
      {
        uint32_t xw;
        xw = acc & ((uint32_t) 0x7FFF);
        acc_len -= 15;
        acc = b >> (8 - acc_len);
        if (v <= mlen)
        {
          if (pass)
          {
            x[v] = r & xw;
          }
          else
          {
            uint32_t cc;
            cc = (uint32_t) CMP(xw, m[v]);
            r = MUX(EQ(cc, 0), r, cc);
          }
        }
        else
        {
          if (!pass)
          {
            r = MUX(EQ(xw, 0), r, 1);
          }
        }
        v++;
      }
    }

    r >>= 1;
    r |= r << 1;
  }

  x[0] = m[0];
  return r & ((uint32_t) 1);
}

