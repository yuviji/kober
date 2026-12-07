typedef unsigned long size_t;
typedef unsigned int uint32_t;
static uint32_t zi_read32(const unsigned char *z)
{
  return (((((unsigned int) z[0]) << 24) | (z[1] << 16)) | (z[2] << 8)) | z[3];
}

size_t zi_dotprod(const unsigned char *z, const unsigned char *v, size_t n)
{
  size_t y;
  uint32_t x;
  for (y = 0; n; n--, z += 4, v++)
  {
    x = zi_read32(z);
    y += x * (*v);
  }

  return y;
}

