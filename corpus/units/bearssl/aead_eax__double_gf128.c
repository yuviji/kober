void double_gf128(unsigned char *dst, const unsigned char *src)
{
  unsigned int cc;
  int i;
  cc = 0x87 & (-(((unsigned int) src[0]) >> 7));
  for (i = 15; i >= 0; i--)
  {
    unsigned int z;
    z = (src[i] << 1) ^ cc;
    cc = z >> 8;
    dst[i] = (unsigned char) z;
  }

}

