typedef unsigned long size_t;
size_t asn1_int_length(const unsigned char *x, size_t xlen)
{
  while ((xlen > 0) && ((*x) == 0))
  {
    x++;
    xlen--;
  }

  if ((xlen == 0) || ((*x) >= 0x80))
  {
    xlen++;
  }
  return xlen;
}

