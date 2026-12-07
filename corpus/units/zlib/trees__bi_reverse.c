unsigned int bi_reverse(unsigned int code, int len)
{
  register unsigned int res = 0;
  do
  {
    res |= code & 1;
    code >>= 1, res <<= 1;
  }
  while ((--len) > 0);
  return res >> 1;
}

