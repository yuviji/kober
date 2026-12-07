static unsigned int mul2(unsigned int x)
{
  x <<= 1;
  return x ^ (((unsigned int) (-((int) (x >> 8)))) & 0x11B);
}

unsigned int mul9(unsigned int x)
{
  return x ^ mul2(mul2(mul2(x)));
}

