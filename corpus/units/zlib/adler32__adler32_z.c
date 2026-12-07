typedef unsigned long size_t;
typedef size_t z_size_t;
typedef unsigned char Byte;
typedef unsigned long uLong;
typedef Byte Bytef;
uLong adler32_z(uLong adler, const Bytef *buf, z_size_t len)
{
  unsigned long sum2;
  unsigned int n;
  sum2 = (adler >> 16) & 0xffff;
  adler &= 0xffff;
  if (len == 1)
  {
    adler += buf[0];
    if (adler >= 65521U)
      adler -= 65521U;
    sum2 += adler;
    if (sum2 >= 65521U)
      sum2 -= 65521U;
    return adler | (sum2 << 16);
  }
  if (buf == 0)
    return 1L;
  if (len < 16)
  {
    while (len--)
    {
      adler += *(buf++);
      sum2 += adler;
    }

    if (adler >= 65521U)
      adler -= 65521U;
    sum2 %= 65521U;
    return adler | (sum2 << 16);
  }
  while (len >= 5552)
  {
    len -= 5552;
    n = 5552 / 16;
    do
    {
      {
        adler += buf[0];
        sum2 += adler;
      }
      ;
      {
        adler += buf[0 + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[0 + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(0 + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      {
        adler += buf[0 + 4];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(0 + 4) + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[(0 + 4) + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[((0 + 4) + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      ;
      {
        adler += buf[8];
        sum2 += adler;
      }
      ;
      {
        adler += buf[8 + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[8 + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(8 + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      {
        adler += buf[8 + 4];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(8 + 4) + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[(8 + 4) + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[((8 + 4) + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      ;
      ;
      buf += 16;
    }
    while (--n);
    adler %= 65521U;
    sum2 %= 65521U;
  }

  if (len)
  {
    while (len >= 16)
    {
      len -= 16;
      {
        adler += buf[0];
        sum2 += adler;
      }
      ;
      {
        adler += buf[0 + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[0 + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(0 + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      {
        adler += buf[0 + 4];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(0 + 4) + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[(0 + 4) + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[((0 + 4) + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      ;
      {
        adler += buf[8];
        sum2 += adler;
      }
      ;
      {
        adler += buf[8 + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[8 + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(8 + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      {
        adler += buf[8 + 4];
        sum2 += adler;
      }
      ;
      {
        adler += buf[(8 + 4) + 1];
        sum2 += adler;
      }
      ;
      ;
      {
        adler += buf[(8 + 4) + 2];
        sum2 += adler;
      }
      ;
      {
        adler += buf[((8 + 4) + 2) + 1];
        sum2 += adler;
      }
      ;
      ;
      ;
      ;
      ;
      buf += 16;
    }

    while (len--)
    {
      adler += *(buf++);
      sum2 += adler;
    }

    adler %= 65521U;
    sum2 %= 65521U;
  }
  return adler | (sum2 << 16);
}

