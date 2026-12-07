void byteswap16(unsigned char *buf)
{
  int i;
  for (i = 0; i < 8; i++)
  {
    unsigned int x;
    x = buf[i];
    buf[i] = buf[15 - i];
    buf[15 - i] = x;
  }

}

