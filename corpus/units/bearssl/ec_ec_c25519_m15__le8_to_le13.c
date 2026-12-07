typedef unsigned long size_t;
typedef unsigned int uint32_t;
uint32_t le8_to_le13(uint32_t *dst, const unsigned char *src, size_t len)
{
  uint32_t acc;
  int acc_len;
  acc = 0;
  acc_len = 0;
  while ((len--) > 0)
  {
    acc |= ((uint32_t) (*(src++))) << acc_len;
    acc_len += 8;
    if (acc_len >= 13)
    {
      *(dst++) = acc & 0x1FFF;
      acc >>= 13;
      acc_len -= 13;
    }
  }

  return acc;
}

