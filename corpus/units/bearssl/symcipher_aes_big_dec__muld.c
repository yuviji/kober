static unsigned int mul2(unsigned int x)
{
  x <<= 1;
  return x ^ (((unsigned int) (-((int) (x >> 8)))) & 0x11B);
}

unsigned int muld(unsigned int x)
{
  unsigned int x4;
  x4 = mul2(mul2(x));
  return (x ^ x4) ^ mul2(x4);
}

