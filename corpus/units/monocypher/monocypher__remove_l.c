typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint32_t u32;
typedef uint64_t u64;
static const u32 L[8] = {0x5cf5d3ed, 0x5812631a, 0xa2f79cd6, 0x14def9de, 0x00000000, 0x00000000, 0x00000000, 0x10000000};
static int is_above_l(const u32 x[8])
{
  u64 carry = 1;
  for (size_t i = 0; i < 8; i++)
  {
    carry += ((u64) x[i]) + ((~L[i]) & 0xffffffff);
    carry >>= 32;
  }

  return (int) carry;
}

void remove_l(u32 r[8], const u32 x[8])
{
  u64 carry = (u64) is_above_l(x);
  u32 mask = (~((u32) carry)) + 1;
  for (size_t i = 0; i < 8; i++)
  {
    carry += ((u64) x[i]) + ((~L[i]) & mask);
    r[i] = (u32) carry;
    carry >>= 32;
  }

}

