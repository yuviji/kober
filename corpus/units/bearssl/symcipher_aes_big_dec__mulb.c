static unsigned int mul2(unsigned int x)
{
  x <<= 1;
  return x ^ (((unsigned int) (-((int) (x >> 8)))) & 0x11B);
}

unsigned int mulb(unsigned int x)
{
  unsigned int x2;
  x2 = mul2(x);
  return (x ^ x2) ^ mul2(mul2(x2));
}

