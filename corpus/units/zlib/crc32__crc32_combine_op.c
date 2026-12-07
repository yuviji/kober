typedef unsigned long uLong;
typedef unsigned int z_crc_t;
static z_crc_t multmodp(z_crc_t a, z_crc_t b)
{
  z_crc_t m;
  z_crc_t p;
  m = ((z_crc_t) 1) << 31;
  p = 0;
  for (;;)
  {
    if (a & m)
    {
      p ^= b;
      if ((a & (m - 1)) == 0)
        break;
    }
    m >>= 1;
    b = (b & 1) ? ((b >> 1) ^ 0xedb88320) : (b >> 1);
  }

  return p;
}

uLong crc32_combine_op(uLong crc1, uLong crc2, uLong op)
{
  return multmodp(op, crc1) ^ (crc2 & 0xffffffff);
}

