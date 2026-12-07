typedef unsigned int uint32_t;
typedef uint32_t BF_word;
static const unsigned char BF_atoi64[0x60] = {64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 0, 1, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 64, 64, 64, 64, 64, 64, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 64, 64, 64, 64, 64, 64, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 64, 64, 64, 64, 64};
int BF_decode(BF_word *dst, const char *src, int size)
{
  unsigned char *dptr = (unsigned char *) dst;
  unsigned char *end = dptr + size;
  const unsigned char *sptr = (const unsigned char *) src;
  unsigned int tmp;
  unsigned int c1;
  unsigned int c2;
  unsigned int c3;
  unsigned int c4;
  do
  {
    {
      tmp = (unsigned char) (*(sptr++));
      if (((unsigned int) (tmp -= 0x20)) >= 0x60)
        return -1;
      tmp = BF_atoi64[tmp];
      if (tmp > 63)
        return -1;
      c1 = tmp;
    }
    ;
    {
      tmp = (unsigned char) (*(sptr++));
      if (((unsigned int) (tmp -= 0x20)) >= 0x60)
        return -1;
      tmp = BF_atoi64[tmp];
      if (tmp > 63)
        return -1;
      c2 = tmp;
    }
    ;
    *(dptr++) = (c1 << 2) | ((c2 & 0x30) >> 4);
    if (dptr >= end)
      break;
    {
      tmp = (unsigned char) (*(sptr++));
      if (((unsigned int) (tmp -= 0x20)) >= 0x60)
        return -1;
      tmp = BF_atoi64[tmp];
      if (tmp > 63)
        return -1;
      c3 = tmp;
    }
    ;
    *(dptr++) = ((c2 & 0x0F) << 4) | ((c3 & 0x3C) >> 2);
    if (dptr >= end)
      break;
    {
      tmp = (unsigned char) (*(sptr++));
      if (((unsigned int) (tmp -= 0x20)) >= 0x60)
        return -1;
      tmp = BF_atoi64[tmp];
      if (tmp > 63)
        return -1;
      c4 = tmp;
    }
    ;
    *(dptr++) = ((c3 & 0x03) << 6) | c4;
  }
  while (dptr < end);
  return 0;
}

