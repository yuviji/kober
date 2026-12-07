static unsigned int mul2(unsigned int x)
{
  x <<= 1;
  return x ^ (((unsigned int) (-((int) (x >> 8)))) & 0x11B);
}

unsigned int mule(unsigned int x)
{
  unsigned int x2;
  unsigned int x4;
  x2 = mul2(x);
  x4 = mul2(x2);
  return (x2 ^ x4) ^ mul2(x4);
}

