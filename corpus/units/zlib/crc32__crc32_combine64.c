typedef unsigned long uLong;
typedef unsigned int z_crc_t;
static const z_crc_t x2n_table[] = {0x40000000, 0x20000000, 0x08000000, 0x00800000, 0x00008000, 0xedb88320, 0xb1e6b092, 0xa06a2517, 0xed627dae, 0x88d14467, 0xd7bbfe6a, 0xec447f11, 0x8e7ea170, 0x6427800e, 0x4d47bae0, 0x09fe548f, 0x83852d0f, 0x30362f1a, 0x7b5a9cc3, 0x31fec169, 0x9fec022a, 0x6c8dedc4, 0x15d6874d, 0x5fde7a4e, 0xbad90e37, 0x2e4e5eef, 0x4eaba214, 0xa8a472c0, 0x429a969e, 0x148d302a, 0xc40ba6d0, 0xc4e22c3c};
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

static z_crc_t x2nmodp(long n, unsigned int k)
{
  z_crc_t p;
  p = ((z_crc_t) 1) << 31;
  while (n)
  {
    if (n & 1)
      p = multmodp(x2n_table[k & 31], p);
    n >>= 1;
    k++;
  }

  return p;
}

uLong crc32_combine64(uLong crc1, uLong crc2, long len2)
{
  return multmodp(x2nmodp(len2, 3), crc1) ^ (crc2 & 0xffffffff);
}

