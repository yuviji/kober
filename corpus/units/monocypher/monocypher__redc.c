typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
typedef uint32_t u32;
typedef uint64_t u64;
static const u32 L[8] = {0x5cf5d3ed, 0x5812631a, 0xa2f79cd6, 0x14def9de, 0x00000000, 0x00000000, 0x00000000, 0x10000000};
static void multiply(u32 p[16], const u32 a[8], const u32 b[8])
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

static void remove_l(u32 r[8], const u32 x[8])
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

void redc(u32 u[8], u32 x[16])
{
  static const u32 k[8] = {0x12547e1b, 0xd2b51da3, 0xfdba84ff, 0xb1a206f2, 0xffa36bea, 0x14e75438, 0x6fe91836, 0x9db6c6f2};
  u32 s[8] = {0};
  for (size_t i = 0; i < 8; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < (8 - i); j++)
    {
      carry += s[i + j] + (((u64) x[i]) * k[j]);
      s[i + j] = (u32) carry;
      carry >>= 32;
    }

  }

  u32 t[16] = {0};
  multiply(t, s, L);
  u64 carry = 0;
  for (size_t i = 0; i < 16; i++)
  {
    carry += ((u64) t[i]) + x[i];
    t[i] = (u32) carry;
    carry >>= 32;
  }

  remove_l(u, t + 8);
  crypto_wipe(s, sizeof(s));
  crypto_wipe(t, sizeof(t));
}

