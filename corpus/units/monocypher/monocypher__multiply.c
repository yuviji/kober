typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint32_t u32;
typedef uint64_t u64;
void multiply(u32 p[16], const u32 a[8], const u32 b[8])
{
  for (size_t i = 0; i < 8; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < 8; j++)
    {
      carry += p[i + j] + (((u64) a[i]) * b[j]);
      p[i + j] = (u32) carry;
      carry >>= 32;
    }

    p[i + 8] = (u32) carry;
  }

}

