unsigned int gf256red(unsigned int x)
{
  unsigned int y;
  y = x >> 8;
  return ((((x ^ y) ^ (y << 1)) ^ (y << 3)) ^ (y << 4)) & 0xFF;
}

