typedef unsigned long size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
void crypto_wipe(void *secret, size_t size);
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;
static u32 load32_le(const u8 s[4])
{
  return (((((u32) s[0]) << 0) | (((u32) s[1]) << 8)) | (((u32) s[2]) << 16)) | (((u32) s[3]) << 24);
}

static void store32_le(u8 out[4], u32 in)
{
  out[0] = in & 0xff;
  out[1] = (in >> 8) & 0xff;
  out[2] = (in >> 16) & 0xff;
  out[3] = (in >> 24) & 0xff;
}

static void load32_le_buf(u32 *dst, const u8 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    dst[i] = load32_le(src + (i * 4));
  }

}

static void store32_le_buf(u8 *dst, const u32 *src, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    store32_le(dst + (i * 4), src[i]);
  }

}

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

static void mod_l(u8 reduced[32], const u32 x[16])
{
  static const u32 r[9] = {0x0a2c131b, 0xed9ce5a3, 0x086329a7, 0x2106215d, 0xffffffeb, 0xffffffff, 0xffffffff, 0xffffffff, 0xf};
  u32 xr[25] = {0};
  for (size_t i = 0; i < 9; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < 16; j++)
    {
      carry += xr[i + j] + (((u64) r[i]) * x[j]);
      xr[i + j] = (u32) carry;
      carry >>= 32;
    }

    xr[i + 16] = (u32) carry;
  }

  for (size_t _i_ = 0; _i_ < 8; _i_++)
    xr[_i_] = 0;

  for (size_t i = 0; i < 8; i++)
  {
    u64 carry = 0;
    for (size_t j = 0; j < (8 - i); j++)
    {
      carry += xr[i + j] + (((u64) xr[i + 16]) * L[j]);
      xr[i + j] = (u32) carry;
      carry >>= 32;
    }

  }

  u64 carry = 1;
  for (size_t i = 0; i < 8; i++)
  {
    carry += ((u64) x[i]) + ((~xr[i]) & 0xffffffff);
    xr[i] = (u32) carry;
    carry >>= 32;
  }

  remove_l(xr, xr);
  store32_le_buf(reduced, xr, 8);
  crypto_wipe(xr, sizeof(xr));
}

void crypto_eddsa_reduce(u8 reduced[32], const u8 expanded[64])
{
  u32 x[16];
  load32_le_buf(x, expanded, 16);
  mod_l(reduced, x);
  crypto_wipe(x, sizeof(x));
}

