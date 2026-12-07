typedef unsigned int uint32_t;
uint32_t t0_parse7E_unsigned(const unsigned char **p)
{
  uint32_t x;
  x = 0;
  for (;;)
  {
    unsigned int y;
    y = *((*p)++);
    x = (x << 7) | ((uint32_t) (y & 0x7F));
    if (y < 0x80)
    {
      return x;
    }
  }

}

