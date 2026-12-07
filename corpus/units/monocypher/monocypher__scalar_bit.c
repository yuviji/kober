typedef unsigned char uint8_t;
typedef uint8_t u8;
int scalar_bit(const u8 s[32], int i)
{
  if (i < 0)
  {
    return 0;
  }
  return (s[i >> 3] >> (i & 7)) & 1;
}

